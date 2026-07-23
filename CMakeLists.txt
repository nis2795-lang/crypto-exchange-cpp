cmake_minimum_required(VERSION 3.20)
project(crypto-exchange VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Compiler warnings
if(CMAKE_CXX_COMPILER_ID MATCHES "Clang|GNU")
    add_compile_options(-Wall -Wextra -Wpedantic -Werror)
endif()

# Include directories
add_library(exchange_core INTERFACE)
target_include_directories(exchange_core INTERFACE ${CMAKE_CURRENT_SOURCE_DIR}/include)

enable_testing()
add_subdirectory(tests)
add_subdirectory(benchmarks)

# Subdirectories for future phases
add_subdirectory(apps)
# add_subdirectory(src)
