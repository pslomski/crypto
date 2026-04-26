include_guard(GLOBAL)

message(STATUS "CompileSettings: Loading for ${CRYPTO_PROJECT_NAME}")

set(CMAKE_C_STANDARD 23)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS ON)
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS ON)

add_compile_options(-Wall -Wextra -pedantic -Werror -m64)

message(STATUS "CompileSettings: Module loaded from ${CRYPTO_PROJECT_NAME}")
