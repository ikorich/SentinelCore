#include <sentinel/version.hpp>

#include <iostream>
#include <thread>

int main() {
    std::cout << "SentinelCore " << sentinel::version() << '\n';

    std::jthread worker([] {
        std::cout << "Hello from a C++23 worker thread.\n";
    });
}
