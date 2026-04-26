cmake_minimum_required(VERSION 3.24...3.30.2 FATAL_ERROR)

if (CMAKE_VERSION VERSION_GREATER_EQUAL 3.24.0)
    cmake_policy(SET CMP0135 NEW)
endif()

# Project Includes
include(project.cmake)
include(version.cmake)
include(dependencies.cmake)

# Build Type Configuration
set(VALID_BUILD_TYPES "Debug" "Release" "RelWithDebInfo" "MinSizeRel")

if (NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE "Release")
    message(STATUS "${CRYPTO_PROJECT_NAME}: No build type specified. Defaulting to Release.")
    set(CMAKE_BUILD_TYPE "${CMAKE_BUILD_TYPE}" CACHE STRING "Choose the type of build." FORCE)

    set_property(CACHE CMAKE_BUILD_TYPE PROPERTY STRINGS ${VALID_BUILD_TYPES})
endif()

if (CMAKE_BUILD_TYPE AND NOT CMAKE_BUILD_TYPE IN_LIST VALID_BUILD_TYPES)
    message(FATAL_ERROR "${CRYPTO_PROJECT_NAME}: Invalid build type specified: ${CMAKE_BUILD_TYPE}. Valid options are: ${VALID_BUILD_TYPES}")
endif()

# Language standard
include(cmake/LanguageStandard.cmake)

# Build Options
option(CRYPTO_BUILD_TESTS "Enable building tests" OFF)

# Project Definition
project(${CRYPTO_PROJECT_NAME}
    LANGUAGES C CXX
    VERSION ${CRYPTO_PROJECT_VERSION}
)

set(CRYPTO_ROOT_PATH ${CMAKE_CURRENT_LIST_DIR})
message(STATUS "CRYPTO_ROOT_PATH: ${CRYPTO_ROOT_PATH}")

set(CRYPTO_SRC_PATH "${CRYPTO_ROOT_PATH}/src")
set(CRYPTO_PROGRAMS_PATH "${CRYPTO_ROOT_PATH}/programs")

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Find dependencies
find_package(OpenSSL REQUIRED)

if (CRYPTO_BUILD_TESTS)
    find_package(GTest QUIET)
    if (NOT GTest_FOUND)
        message(STATUS "${CRYPTO_PROJECT_NAME}: Google Test not found. Using FetchContent to download.")
        include(FetchContent)
        FetchContent_Declare(
            googletest
            URL https://github.com/google/googletest/archive/refs/tags/v1.14.0.zip
        )
        FetchContent_MakeAvailable(googletest)
    endif()

    find_package(benchmark QUIET)
    if (NOT benchmark_FOUND)
        message(STATUS "${CRYPTO_PROJECT_NAME}: Google Benchmark not found. Using FetchContent to download.")
        include(FetchContent)
        FetchContent_Declare(
            benchmark
            URL https://github.com/google/benchmark/archive/refs/tags/v1.8.3.zip
        )
        set(BENCHMARK_ENABLE_TESTING OFF CACHE BOOL "Disable benchmark tests")
        FetchContent_MakeAvailable(benchmark)
    endif()
endif()

# Shared Modules
include(cmake/SharedModules.cmake)

# Subdirectories
add_subdirectory(src)
add_subdirectory(programs)

if (CRYPTO_BUILD_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif()

# Build Summary
message(STATUS "${CRYPTO_PROJECT_NAME}: Using build type: ${CMAKE_BUILD_TYPE}")
