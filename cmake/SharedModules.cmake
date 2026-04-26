include_guard(GLOBAL)

message(STATUS "SharedModules: Loading for ${CRYPTO_PROJECT_NAME}")

# Module Loader Function
set(_BOLD_SHARED_MODULES_DIR "${CMAKE_CURRENT_LIST_DIR}")

function(crypto_load_shared_module module_name)
    set(_module_path "${_BOLD_SHARED_MODULES_DIR}/${module_name}.cmake")

    if(EXISTS "${_module_path}")
        include("${_module_path}")
        message(STATUS "SharedModules: Loaded module '${module_name}' from ${CRYPTO_PROJECT_NAME}")
    else()
        message(WARNING "SharedModules: Module '${module_name}' not found at ${_module_path}")
    endif()
endfunction()

# Load Modules
# crypto_load_shared_module("CodeCoverage")
# crypto_load_shared_module("Sanitizers")

message(STATUS "SharedModules: All modules loaded from ${CRYPTO_PROJECT_NAME}")
