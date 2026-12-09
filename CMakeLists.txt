cmake_minimum_required(VERSION 3.20)

project(
    ugc_2d_lib
    VERSION 0.1.0
    DESCRIPTION "Unconstrained Guillotine Cuts Library"
    LANGUAGES CXX
)

# Prevent in-source builds
if(CMAKE_SOURCE_DIR STREQUAL CMAKE_BINARY_DIR)
    message(FATAL_ERROR "In-source builds are not allowed. Use a separate build directory (e.g., cmake -B build).")
endif()

option(BUILD_TESTS "Build unit tests" OFF)

# Export compile_commands.json for IDEs and clangd
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Library target (use STATIC, SHARED, or INTERFACE as needed)
add_library(ugc_2d_lib
            SHARED
        src/UGC_2D.cpp
        tests/dev/main.cpp
)

#add_library(my_lib::my_lib ALIAS my_lib)

target_compile_features(ugc_2d_lib PUBLIC cxx_std_20)

set_target_properties(ugc_2d_lib PROPERTIES
    CXX_EXTENSIONS OFF
    POSITION_INDEPENDENT_CODE ON
)

target_include_directories(ugc_2d_lib
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
        $<INSTALL_INTERFACE:include>
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/src
)

# Warning flags scoped to this target
if(MSVC)
    target_compile_options(ugc_2d_lib PRIVATE /W4 /permissive-)
else()
    target_compile_options(ugc_2d_lib PRIVATE -Wall -Wextra -Wpedantic)
endif()

# Optional tests
if(BUILD_TESTS)
    #enable_testing()
    add_subdirectory(tests)
endif()
