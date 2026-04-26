# Benchmarks

message(STATUS "${CRYPTO_PROJECT_NAME}: Configuring Benchmark build.")

# Helper function to add Benchmarks
function(add_benchmark test_name)
    # Create the benchmark executable
    add_executable(${test_name} ${ARGN})
    
    # Link against Google Benchmark
    target_link_libraries(${test_name} PRIVATE
        benchmark::benchmark
        OpenSSL::SSL
        ${LIB_NAME}
    )
    
    # Benchmarks are not registered with CTest by default
    message(STATUS "${CRYPTO_PROJECT_NAME}: Added benchmark '${test_name}'")
endfunction()

# Add SHA256 benchmarks
add_benchmark(BenchSha256 sha/BenchSha256.cpp)
