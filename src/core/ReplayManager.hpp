#pragma once

#include "Session.hpp"
#include "../storage/DataManager.hpp"

#include <optional>
#include <vector>
#include <string>
#include <cstdint>
namespace replay {
class ReplayManager {
private:
    std::vector<Session> m_sessions;
    std::optional<size_t> m_activeSession;
    std::optional<size_t> m_activeAttempt;
    uint64_t m_nextID = 1;
    // Auto-save yep
    float m_saveAccumulator = 0.f;
    static constexpr float SAVE_INTERVAL = 5.f;
    void save();
public:
// bro, i tired is 02:00 am
    ReplayManager();
    static ReplayManager& get();
    void beginSession(
        int levelID,
        const std::string& levelName,
        bool practiceMode
    );
    void beginAttempt();
    void updateAttempt(
        float dt,
        float progress
    );
    void finishAttempt(
        AttemptEnd reason,
        float progress
    );
    void endSession();
    const std::vector<Session>& getSessions() const;
    bool hasActiveSession() const;
    bool hasActiveAttempt() const;
 };
}
// wsp
