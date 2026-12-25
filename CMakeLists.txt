cmake_minimum_required(VERSION 3.21)

project(Template VERSION 1.0.0)

# --------------------------------------------------
# C++23
# --------------------------------------------------

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# --------------------------------------------------
# Compiler configuration
# --------------------------------------------------

set(CMAKE_CXX_VISIBILITY_PRESET hidden)

set(CMAKE_CXX_SCAN_FOR_MODULES OFF)
set(CMAKE_CXX_MODULE_STD OFF)

cmake_policy(SET CMP0069 NEW)

# --------------------------------------------------
# Geode SDK
# --------------------------------------------------

if (NOT DEFINED ENV{GEODE_SDK})
    message(FATAL_ERROR
        "Unable to find Geode SDK! Please define GEODE_SDK."
    )
endif()

message(STATUS "Found Geode: $ENV{GEODE_SDK}")

add_subdirectory(
    $ENV{GEODE_SDK}
    ${CMAKE_CURRENT_BINARY_DIR}/geode
)
# --------------------------------------------------
# Source files
# --------------------------------------------------

file(GLOB_RECURSE SOURCES CONFIGURE_DEPENDS
src/*.cpp
)
add_library(${PROJECT_NAME} SHARED ${SOURCES})
# --------------------------------------------------
# Include directories
# --------------------------------------------------

target_include_directories(${PROJECT_NAME} PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/include"
)

# --------------------------------------------------
# Link libraries
# --------------------------------------------------

target_link_libraries(${PROJECT_NAME}
    box2d
    xblaze-geode-api
)
# --------------------------------------------------
# Configure Geode mod
# --------------------------------------------------

setup_geode_mod(${PROJECT_NAME})

# --------------------------------------------------
# Build information
# --------------------------------------------------

message(STATUS "GD Studio Core sources:")

foreach(SOURCE ${SOURCES})
    message(STATUS "  ${SOURCE}")
endforeach()
