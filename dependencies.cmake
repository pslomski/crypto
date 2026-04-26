include_guard(GLOBAL)
include(project.cmake)

# CMocka Dependency

# Repository name
set(CRYPTO_CMOCKA_REPO cmocka
    CACHE STRING "${CRYPTO_PROJECT_NAME}: cmocka repositor name")

# Repository URL
set(CRYPTO_CMOCKA_URL https://gitlab.com/cmocka/cmocka.git
    CACHE STRING "${CRYPTO_PROJECT_NAME}: cmocka repository url")

# Google Test Framework

# Repository name
set(CRYPTO_GTEST_REPO googletest
    CACHE STRING "${CRYPTO_PROJECT_NAME}: googletest repository name")

# Repository URL
set(CRYPTO_GTEST_URL https://github.com/google/googletest.git
    CACHE STRING "${CRYPTO_PROJECT_NAME}: googletest repository url")

# Google Benchmark Framework

# Repository name
set(CRYPTO_BENCHMARK_REPO benchmark
    CACHE STRING "${CRYPTO_PROJECT_NAME}: benchmark repository name")

# Repository URL
set(CRYPTO_BENCHMARK_URL https://github.com/google/benchmark.git
    CACHE STRING "${CRYPTO_PROJECT_NAME}: benchmark repository url")
