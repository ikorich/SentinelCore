#pragma once

#include <memory_resource>
#include <mutex>

#include <sentinel/resources/allocations_stats.hpp>

namespace sentinel {

class CountingResource final : public std::pmr::memory_resource {
public:
    explicit CountingResource(std::pmr::memory_resource* upstream =
                              std::pmr::get_default_resource());
    
    [[nodiscard]] AllocationStats snapshot() const;
    
private:
    void* do_allocate(std::size_t bytes, std::size_t alignment) override;
    void do_deallocate(void* pointer,
                       std::size_t bytes,
                       std::size_t alignment) override;
    bool do_is_equal(const std::pmr::memory_resource& other) const noexcept override;
private:
    std::pmr::memory_resource* upstream_;
    mutable std::mutex mutex_;
    
    AllocationStats stats_{};
};

}
