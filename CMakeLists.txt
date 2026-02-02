# Minimum CMake version
cmake_minimum_required(VERSION 3.10)

# Option to select build type (Debug or Release)
if(NOT CMAKE_BUILD_TYPE)
	set(CMAKE_BUILD_TYPE Debug CACHE STRING "Choose the type of build." FORCE)
endif()
message(STATUS "Build type: ${CMAKE_BUILD_TYPE}")

# Project name
project(TokenPastingMetaprogramming LANGUAGES CXX)

# Add executable target
add_executable(TokenPastingMetaprogramming main.cpp)

# Set C++ standard to C++20
set_target_properties(TokenPastingMetaprogramming PROPERTIES
	CXX_STANDARD 20
	CXX_STANDARD_REQUIRED YES
	CXX_EXTENSIONS NO
)

# Enable all warnings and treat warnings as errors (GCC/Clang)
if (CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
	target_compile_options(TokenPastingMetaprogramming PRIVATE -Wall -Wextra -Werror)
elseif (CMAKE_CXX_COMPILER_ID STREQUAL "MSVC")
	target_compile_options(TokenPastingMetaprogramming PRIVATE /W4 /WX)
endif()
