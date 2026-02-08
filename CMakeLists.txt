cmake_minimum_required(VERSION 4.2.3)
project(imgart VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Set output directories
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin")
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/lib")
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/lib")

# Main library
add_library(imgart_lib
    src/image.cpp
    src/filters/grayscale.cpp
    src/filters/blur.cpp
    src/filters/edge.cpp
    src/filters/quantize.cpp
    src/pipeline.cpp
)

target_include_directories(imgart_lib PUBLIC include)
target_include_directories(imgart_lib PRIVATE third_party)

# CLI executable
add_executable(imgart src/main.cpp)
target_link_libraries(imgart PRIVATE imgart_lib)

# Enable AddressSanitizer in debug builds
if(CMAKE_BUILD_TYPE STREQUAL "Debug")
    target_compile_options(imgart_lib PRIVATE -fsanitize=address -fno-omit-frame-pointer)
    target_link_options(imgart_lib PRIVATE -fsanitize=address)
    target_compile_options(imgart PRIVATE -fsanitize=address -fno-omit-frame-pointer)
    target_link_options(imgart PRIVATE -fsanitize=address)
endif()