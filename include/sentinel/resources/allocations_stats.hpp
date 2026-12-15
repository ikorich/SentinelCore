#pragma once

#include <cstddef>

namespace sentinel {

struct AllocationStats {
    std::size_t allocation_count;
    std::size_t deallocation_count;
    std::size_t bytes_outstanding;
    std::size_t peak_bytes_outstanding;
};

}
