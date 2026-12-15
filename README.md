# SentinelCore

SentinelCore is a portable C++23 library for bounded asynchronous task
execution and explicit memory-resource instrumentation.

The project explores practical systems-library design: predictable
backpressure, clear task and shutdown semantics, allocator observability,
and portable performance measurement.

## Status

Early-stage project. The initial milestone targets a bounded executor,
task handles, a counting `std::pmr::memory_resource`, tests, and benchmarks.
