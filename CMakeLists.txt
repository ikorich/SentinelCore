cmake_minimum_required(VERSION 4.5)

project(SentinelCore VERSION 0.1.0 LANGUAGES CXX)

add_library(sentinel_core src/version.cpp)
add_library(SentinelCore::sentinel_core ALIAS sentinel_core)

target_compile_features(sentinel_core PUBLIC cxx_std_23)
target_include_directories(sentinel_core
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
        $<INSTALL_INTERFACE:include>
)

add_executable(sentinel_hello examples/hello.cpp)
target_link_libraries(sentinel_hello PRIVATE SentinelCore::sentinel_core)
target_compile_features(sentinel_hello PRIVATE cxx_std_23)
