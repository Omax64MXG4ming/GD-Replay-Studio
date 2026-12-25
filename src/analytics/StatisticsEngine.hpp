#pragma once

#include "../core/Session.hpp"

namespace replay {

struct LevelStatistics {
// Ger Level statics ( i think so)
    int totalAttempts = 0;
    int completedAttempts = 0;
    float bestProgress = 0.f;
    float averageProgress = 0.f;
    float totalPlayTime = 0.f;

};

class StatisticsEngine {
public:
    static LevelStatistics calculate(
        const std::vector<Session>& sessions,
        int levelID
    );
};

}
