cmake_minimum_required(VERSION 3.14)
project(sampling_tree VERSION 0.1.0 LANGUAGES CXX)

# Set C++17 standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Library source files
add_library(sampling_tree INTERFACE)
target_include_directories(sampling_tree INTERFACE
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:include>
)

# Fetch Catch2 for testing
include(FetchContent)
FetchContent_Declare(
    Catch2
    GIT_REPOSITORY https://github.com/catchorg/Catch2.git
    GIT_TAG v3.5.2
)
FetchContent_MakeAvailable(Catch2)

# Enable testing
enable_testing()

# Test executable
add_executable(sampling_tree_tests
    tests/test_bounding_box.cpp
    tests/test_sampling_tree.cpp
)

target_link_libraries(sampling_tree_tests PRIVATE
    sampling_tree
    Catch2::Catch2WithMain
)

# Add test
include(CTest)
include(Catch)
catch_discover_tests(sampling_tree_tests)

# Tools
add_executable(visualize_tree
    tools/visualize_tree.cpp
)

target_link_libraries(visualize_tree PRIVATE
    sampling_tree
)
