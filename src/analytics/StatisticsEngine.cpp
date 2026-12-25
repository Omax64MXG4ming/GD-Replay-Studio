#include "StatisticsEngine.hpp"
#include <algorithm>

namespace replay {

LevelStatistics StatisticsEngine::calculate(
    const std::vector<Session>& sessions,
    int levelID
) {
  
    LevelStatistics stats;
    float progressSum = 0.f;
  
    for (const auto& session : sessions) {
        if (session.levelID != levelID)
            continue;

        for (const auto& attempt : session.attempts) {
            stats.totalAttempts++;

            stats.bestProgress = std::max(
                stats.bestProgress,
                attempt.progress
            );
// welp, cN je usually Do AN replace
            progressSum += attempt.progress;
            stats.totalPlayTime += attempt.duration;

            if (attempt.completed)
                stats.completedAttempts++;
      }
    }
    if (stats.totalAttempts > 0) {
        stats.averageProgress =
            progressSum / stats.totalAttempts;
    }
    return stats;
 }
}
