cmake_minimum_required(VERSION 3.17)
project(disk-analyzer VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_library(filesystem
    src/filesystem/directory_scanner.cpp
)

target_include_directories(filesystem
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/include/filesystem
)

target_compile_options(filesystem
    PRIVATE
        -Wall
        -Wextra
        -Wpedantic
)

add_library(cli
    src/cli/options.cpp
    src/cli/report.cpp
)

target_link_libraries(cli
    PUBLIC
        filesystem
)

configure_file(
    "${CMAKE_CURRENT_SOURCE_DIR}/include/version.hpp.in"
    "${CMAKE_CURRENT_BINARY_DIR}/generated/version.hpp"
    @ONLY
)

target_include_directories(cli
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/include/cli
        "${CMAKE_CURRENT_BINARY_DIR}/generated"
)

target_compile_options(cli
    PRIVATE
        -Wall
        -Wextra
        -Wpedantic
)

add_executable(DiskAnalyzer
    src/main.cpp
)

target_link_libraries(DiskAnalyzer
    PRIVATE
        filesystem
        cli
)

target_compile_options(DiskAnalyzer
    PRIVATE
        -Wall
        -Wextra
        -Wpedantic
)
