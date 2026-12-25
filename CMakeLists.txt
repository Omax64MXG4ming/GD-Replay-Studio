cmake_minimum_required(VERSION 3.21)

project(GDReplayStudio VERSION 1.0.0)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Geode REQUIRED)

# Proposed Structure :/
add_library(${PROJECT_NAME} SHARED
    src/main.cpp

    src/core/Session.cpp
    src/core/Attempt.cpp
    src/core/ReplayManager.cpp

    src/tracking/SessionTracker.cpp
    src/tracking/ProgressTracker.cpp

    src/analytics/StatisticsEngine.cpp

    src/storage/DataManager.cpp

    src/ui/DashboardLayer.cpp
    src/ui/LevelDetailsLayer.cpp
    src/ui/TimelineLayer.cpp
)

setup_geode_mod(${PROJECT_NAME})
