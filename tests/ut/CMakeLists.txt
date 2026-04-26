# Unit Tests

message(STATUS "${CRYPTO_PROJECT_NAME}: Configuring UT build.")

# Helper function to add Unit Tests
function(add_unit_test test_name)
    # Create the test executable
    add_executable(${test_name} ${ARGN})
    
    # Link against Google Test
    target_link_libraries(${test_name} PRIVATE
        GTest::gtest
        GTest::gtest_main
        ${LIB_NAME}
    )
    
    # Add the test to CTest
    add_test(NAME ${test_name} COMMAND ${test_name})
    
    message(STATUS "${CRYPTO_PROJECT_NAME}: Added unit test '${test_name}'")
endfunction()

# Add SHA256 unit tests
add_unit_test(TestSha256 sha/TestSha256.cpp)
