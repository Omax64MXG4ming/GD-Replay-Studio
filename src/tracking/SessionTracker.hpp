#pragma once
#include "../core/ReplayManager.hpp"
#include <string>

namespace replay {
class SessionTracker {
private:
    bool m_active = false;
    bool m_attemptActive = false;
    bool m_practiceMode = false;

public:
    static SessionTracker& get();
    void start(
        int levelID,
        const std::string& levelName,
        bool practiceMode
    );
    void tick(
        float dt,
        float progress
    );
    void onDeath(float progress);
    void onReset(float progress);
    void onComplete();
    void stop(float progress);
    bool isActive() const;
    bool isPracticeMode() const;
 };
}
