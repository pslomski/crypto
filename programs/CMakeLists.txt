# Source Configuration
message(STATUS "${CRYPTO_PROJECT_NAME}: Configuring programs build.")

# Path Configuration
# set(CRYPTO_PROGRAMS_PATH "${CRYPTO_ROOT_PATH}/programs")  # Moved to main CMakeLists.txt
# message(STATUS "CRYPTO_PROGRAMS_PATH: ${CRYPTO_PROGRAMS_PATH}")

# Source Files
set(CRYPTO_LIB_SRC_FILES
    "${CRYPTO_PROGRAMS_PATH}/crypto_test.cpp"
)

message(STATUS "CRYPTO_LIB_SRC_FILES: ${CRYPTO_LIB_SRC_FILES}")
add_executable(crypto_test ${CRYPTO_LIB_SRC_FILES})
target_include_directories(crypto_test PRIVATE "${CRYPTO_SRC_PATH}")
target_link_libraries(crypto_test PRIVATE ${LIB_NAME})

message(STATUS "${CRYPTO_PROJECT_NAME}: Programs source files configured.")
