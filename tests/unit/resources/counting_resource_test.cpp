#include <cstddef>
#include <memory_resource>
#include <new>
#include <stdexcept>
#include <thread>
#include <vector>

#include <gtest/gtest.h>

#include <sentinel/resources/counting_resource.hpp>

namespace {

class RecordingResource final : public std::pmr::memory_resource {
public:
    std::size_t last_allocation_size{};
    std::size_t last_allocation_alignment{};

private:
    void* do_allocate(std::size_t bytes, std::size_t alignment) override {
        last_allocation_size = bytes;
        last_allocation_alignment = alignment;
        return std::pmr::new_delete_resource()->allocate(bytes, alignment);
    }

    void do_deallocate(
        void* pointer,
        std::size_t bytes,
        std::size_t alignment) override {
        std::pmr::new_delete_resource()->deallocate(pointer, bytes, alignment);
    }

    bool do_is_equal(const std::pmr::memory_resource& other) const noexcept override {
        return this == &other;
    }
};

class FailingResource final : public std::pmr::memory_resource {
private:
    void* do_allocate(std::size_t, std::size_t) override {
        throw std::bad_alloc{};
    }

    void do_deallocate(void*, std::size_t, std::size_t) override {}

    bool do_is_equal(const std::pmr::memory_resource& other) const noexcept override {
        return this == &other;
    }
};

TEST(CountingResourceTest, StartsWithZeroedStats) {
    sentinel::CountingResource resource;

    const auto stats = resource.snapshot();

    EXPECT_EQ(stats.allocation_count, 0U);
    EXPECT_EQ(stats.deallocation_count, 0U);
    EXPECT_EQ(stats.bytes_outstanding, 0U);
    EXPECT_EQ(stats.peak_bytes_outstanding, 0U);
}

TEST(CountingResourceTest, TracksAllocationAndDeallocationAndPeak) {
    sentinel::CountingResource resource;
    constexpr std::size_t alignment = alignof(std::max_align_t);

    void* first = resource.allocate(64, alignment);
    void* second = resource.allocate(32, alignment);

    auto stats = resource.snapshot();
    EXPECT_EQ(stats.allocation_count, 2U);
    EXPECT_EQ(stats.deallocation_count, 0U);
    EXPECT_EQ(stats.bytes_outstanding, 96U);
    EXPECT_EQ(stats.peak_bytes_outstanding, 96U);

    resource.deallocate(first, 64, alignment);

    stats = resource.snapshot();
    EXPECT_EQ(stats.deallocation_count, 1U);
    EXPECT_EQ(stats.bytes_outstanding, 32U);
    EXPECT_EQ(stats.peak_bytes_outstanding, 96U);

    resource.deallocate(second, 32, alignment);

    stats = resource.snapshot();
    EXPECT_EQ(stats.deallocation_count, 2U);
    EXPECT_EQ(stats.bytes_outstanding, 0U);
    EXPECT_EQ(stats.peak_bytes_outstanding, 96U);
}

TEST(CountingResourceTest, ForwardsAllocationSizeAndAlignment) {
    RecordingResource upstream;
    sentinel::CountingResource resource(&upstream);
    constexpr std::size_t size = 37;
    constexpr std::size_t alignment = 64;

    void* pointer = resource.allocate(size, alignment);

    EXPECT_EQ(upstream.last_allocation_size, size);
    EXPECT_EQ(upstream.last_allocation_alignment, alignment);

    resource.deallocate(pointer, size, alignment);
}

TEST(CountingResourceTest, DoesNotCountFailedUpstreamAllocation) {
    FailingResource upstream;
    sentinel::CountingResource resource(&upstream);

    EXPECT_THROW(
        static_cast<void>(resource.allocate(16, alignof(std::max_align_t))),
        std::bad_alloc);

    const auto stats = resource.snapshot();
    EXPECT_EQ(stats.allocation_count, 0U);
    EXPECT_EQ(stats.bytes_outstanding, 0U);
    EXPECT_EQ(stats.peak_bytes_outstanding, 0U);
}

TEST(CountingResourceTest, RejectsNullUpstream) {
    EXPECT_THROW(sentinel::CountingResource resource(nullptr), std::invalid_argument);
}

TEST(CountingResourceTest, ResourcesCompareEqualOnlyToThemselves) {
    sentinel::CountingResource first;
    sentinel::CountingResource second;

    EXPECT_TRUE(first.is_equal(first));
    EXPECT_FALSE(first.is_equal(second));
}

TEST(CountingResourceTest, TracksConcurrentAllocations) {
    sentinel::CountingResource resource;
    constexpr std::size_t worker_count = 4;
    constexpr std::size_t allocations_per_worker = 500;
    constexpr std::size_t allocation_size = 24;
    constexpr std::size_t alignment = alignof(std::max_align_t);

    {
        std::vector<std::jthread> workers;
        workers.reserve(worker_count);

        for (std::size_t worker = 0; worker < worker_count; ++worker) {
            workers.emplace_back([&resource] {
                for (std::size_t index = 0; index < allocations_per_worker; ++index) {
                    void* pointer = resource.allocate(allocation_size, alignment);
                    resource.deallocate(pointer, allocation_size, alignment);
                }
            });
        }
    }

    const auto stats = resource.snapshot();
    const std::size_t expected_count = worker_count * allocations_per_worker;

    EXPECT_EQ(stats.allocation_count, expected_count);
    EXPECT_EQ(stats.deallocation_count, expected_count);
    EXPECT_EQ(stats.bytes_outstanding, 0U);
    EXPECT_GE(stats.peak_bytes_outstanding, allocation_size);
}

}
