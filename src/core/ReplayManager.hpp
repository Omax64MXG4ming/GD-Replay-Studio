#pragma once

#include "Session.hpp"
#include "../storage/DataManager.hpp"

#include <optional>
#include <vector>
#include <cstdint>

namespace replay {
// enchanted my original workspace
class ReplayManager {
private:
    std::vector<Session> m_sessions;
    std::optional<size_t> m_activeSession;
    std::optional<size_t> m_activeAttempt;
    uint64_t m_nextID = 1;
    ReplayManager();
    void save();
    
public:
    static ReplayManager& get();
    float m_saveAccumulator = 0.f;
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
// why?
