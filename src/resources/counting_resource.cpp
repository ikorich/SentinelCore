#include <memory_resource>
#include <stdexcept>

#include <sentinel/resources/counting_resource.hpp>

namespace sentinel {

CountingResource::CountingResource(std::pmr::memory_resource* upstream) : upstream_(upstream) {
    if (upstream_ == nullptr) {
        throw std::invalid_argument("upstream resource must not be null");
    }
}

AllocationStats CountingResource::snapshot() const {
    std::lock_guard lock(mutex_);
    return stats_;
}

void* CountingResource::do_allocate(std::size_t bytes, std::size_t alignment) {
    void* pointer = upstream_->allocate(bytes, alignment);
    
    try {
        std::lock_guard lock(mutex_);
        ++stats_.allocation_count;
        stats_.bytes_outstanding += bytes;
        
        if (stats_.bytes_outstanding > stats_.peak_bytes_outstanding) {
            stats_.peak_bytes_outstanding = stats_.bytes_outstanding;
        }
    } catch (...) {
        upstream_->deallocate(pointer, bytes, alignment);
        throw;
    }
    
    return pointer;
}

void CountingResource::do_deallocate(void* pointer,
                                     std::size_t bytes,
                                     std::size_t alignment) {
    upstream_->deallocate(pointer, bytes, alignment);
    
    std::lock_guard lock(mutex_);
    ++stats_.deallocation_count;
    stats_.bytes_outstanding -= bytes;
}

bool CountingResource::do_is_equal(const std::pmr::memory_resource& other) const noexcept {
    return this == &other;
}
}
