#include <sentinel/version.hpp>
#include <sentinel/resources/counting_resource.hpp>

#include <iostream>
#include <vector>

int main() {
    std::cout << "SentinelCore " << sentinel::version() << '\n';

    sentinel::CountingResource resource;
    
    {
        std::pmr::vector<int> values{&resource};
        values.reserve(100);
        for (int value = 0; value < 100; ++value) {
            values.push_back(value);
        }
        
        const auto stats = resource.snapshot();
        std::cout << "allocations: " << stats.allocation_count << '\n';
        std::cout << "bytes outstanding: " << stats.bytes_outstanding << '\n';
    }
    
    const auto final_stats = resource.snapshot();
    std::cout << "bytes after vector destruction: "
    << final_stats.bytes_outstanding << '\n';
}
