cmake_minimum_required(VERSION 3.21)

project(GDReplayStudio)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Geode REQUIRED)

add_library(${PROJECT_NAME} SHARED

    src/main.cpp

    # Core
    src/core/ReplayManager.cpp

    # Tracking
    src/tracking/SessionTracker.cpp
    src/tracking/PlayLayerHooks.cpp

    # Storage
    src/storage/DataManager.cpp
)

setup_geode_mod(${PROJECT_NAME})
