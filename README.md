# GD-Replay-Studio
Geode Mod
Welp, HomeMade pizza 
propused Estructure:

```
GD-Replay-Studio/
│
├── mod.json
├── CMakeLists.txt
├── LICENSE
├── README.md
├── .gitignore
│
├── src/
│   ├── main.cpp
│   │
│   ├── core/
│   │   ├── ReplayManager.hpp
│   │   ├── ReplayManager.cpp
│   │   ├── Session.hpp
│   │   ├── Session.cpp
│   │   ├── Attempt.hpp
│   │   └── Attempt.cpp
│   │
│   ├── tracking/
│   │   ├── SessionTracker.hpp
│   │   ├── SessionTracker.cpp
│   │   ├── PlayLayerHooks.cpp
│   │   └── ProgressTracker.cpp
│   │
│   ├── analytics/
│   │   ├── StatisticsEngine.hpp
│   │   └── StatisticsEngine.cpp
│   │
│   ├── storage/
│   │   ├── DataManager.hpp
│   │   └── DataManager.cpp
│   │
│   └── ui/
│       ├── DashboardLayer.hpp
│       ├── DashboardLayer.cpp
│       ├── LevelDetailsLayer.hpp
│       ├── LevelDetailsLayer.cpp
│       ├── TimelineLayer.hpp
│       └── TimelineLayer.cpp
│
├── resources/
│   ├── icons/
│   ├── backgrounds/
│   └── fonts/
│
└── .github/
    └── workflows/
        └── build.yml
```
