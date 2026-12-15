cmake_minimum_required(VERSION 4.0)

project(SentinelCore VERSION 0.1.0 LANGUAGES CXX)

add_library(sentinel_core src/version.cpp
            src/resources/counting_resource.cpp
            )
add_library(SentinelCore::sentinel_core ALIAS sentinel_core)

target_compile_features(sentinel_core PUBLIC cxx_std_23)
target_include_directories(sentinel_core
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
        $<INSTALL_INTERFACE:include>
)
target_sources(sentinel_core
    PUBLIC
        FILE_SET HEADERS
        BASE_DIRS "${CMAKE_CURRENT_SOURCE_DIR}/include"
        FILES
            include/sentinel/version.hpp
            include/sentinel/resources/counting_resource.hpp
            include/sentinel/resources/allocations_stats.hpp
)

add_executable(sentinel_hello examples/hello.cpp)
target_link_libraries(sentinel_hello PRIVATE SentinelCore::sentinel_core)
target_compile_features(sentinel_hello PRIVATE cxx_std_23)

include(CTest)

if(BUILD_TESTING)
    include(FetchContent)

    FetchContent_Declare(
        googletest
        GIT_REPOSITORY https://github.com/google/googletest.git
        GIT_TAG v1.17.0
    )
    FetchContent_MakeAvailable(googletest)

    add_executable(counting_resource_test
        tests/unit/resources/counting_resource_test.cpp
    )
    target_link_libraries(counting_resource_test
        PRIVATE
            SentinelCore::sentinel_core
            GTest::gtest_main
    )

    include(GoogleTest)
    gtest_add_tests(
        TARGET counting_resource_test
        SOURCES tests/unit/resources/counting_resource_test.cpp
    )
endif()
