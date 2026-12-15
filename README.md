# SentinelCore

SentinelCore is a portable C++23 library for bounded asynchronous task
execution and explicit memory-resource instrumentation.

The project explores practical systems-library design: predictable
backpressure, clear task and shutdown semantics, allocator observability,
and portable performance measurement.

## Status

Early-stage project. The initial milestone targets a bounded executor,
task handles, a counting `std::pmr::memory_resource`, tests, and benchmarks.

## Build on macOS

### 1. Install the tools

Install Apple's Command Line Tools and CMake if they are not already
available:

```sh
xcode-select --install
brew install cmake
```

### 2. Configure and build

From the repository root:

```sh
cmake --preset macos-debug
cmake --build --preset macos-debug
```

The preset uses the Apple Clang compiler selected by CMake and requires C++23.
The build creates the `sentinel_core` library and the `sentinel_hello` example.

### 3. Run the example

```sh
./build/macos-debug/sentinel_hello
```

The example links against SentinelCore, prints its library version, and starts
a `std::jthread`. It is a build and integration example; the executor API is
still defined by the design contract and is not implemented yet.

### 4. Open in Xcode (optional)

Generate an Xcode project with a separate build directory:

```sh
cmake -S . -B build/xcode -G Xcode -DCMAKE_CXX_STANDARD=23
cmake --open build/xcode
```
