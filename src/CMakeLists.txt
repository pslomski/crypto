# Source Configuration
message(STATUS "${CRYPTO_PROJECT_NAME}: Configuring src build.")

# Path Configuration
# set(CRYPTO_SRC_PATH "${CRYPTO_ROOT_PATH}/src")  # Moved to main CMakeLists.txt
# message(STATUS "CRYPTO_SRC_PATH: ${CRYPTO_SRC_PATH}")
# Source Files
set(CRYPTO_LIB_SRC_FILES
    crypto.c
    openssl/sha256.cpp
)

add_library(${LIB_NAME} SHARED ${CRYPTO_LIB_SRC_FILES})
target_link_libraries(${LIB_NAME} PRIVATE OpenSSL::SSL OpenSSL::Crypto)
