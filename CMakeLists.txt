cmake_minimum_required(VERSION 3.20)
project(csv_parser CXX)

# Set C++23 standard (falls back to C++20 if not available)
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Enable warnings
if(MSVC)
    add_compile_options(/W4 /WX)
else()
    add_compile_options(-Wall -Wextra -Wpedantic -Werror)
endif()

# Main example executable
add_executable(csv_example example.cpp)

# Optional: Add a test executable
add_executable(csv_test test.cpp)

# Installation
install(FILES csv_parser.hpp DESTINATION include)
