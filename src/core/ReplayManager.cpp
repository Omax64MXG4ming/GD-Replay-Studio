#include <Geode/Geode.hpp>
#include "ReplayManager.hpp"
// welp , Now use geode Hook
#include <algorithm>
#include <chrono>
#include <cmath>
#include <utility>

using namespace geode::prelude;
namespace replay {
// ññññññ , Ese, que Sera de esto / Ni idea 😶
namespace {

uint64_t getTimestamp() {
    using namespace std::chrono;
    return static_cast<uint64_t>(
        duration_cast<milliseconds>(
            system_clock::now().time_since_epoch()
        ).count()
    );
}

float clampProgress(float progress) {
    if (!std::isfinite(progress)) {
        return 0.f;
    }
    return std::clamp(progress, 0.f, 100.f);
}

float safeDelta(float dt) {
    if (!std::isfinite(dt) || dt < 0.f) {
        return 0.f;
    }
    return dt;
}

}

// Constructor
ReplayManager::ReplayManager() {
    m_sessions = DataManager::load();
    for (const auto& session : m_sessions) {
        m_nextID = std::max(
            m_nextID,
            session.id + 1
        );
        for (const auto& attempt : session.attempts) {
            m_nextID = std::max(
                m_nextID,
                attempt.id + 1
            );
        }
    }
}

// Singleton
ReplayManager& ReplayManager::get() {
    static ReplayManager instance;
    return instance;
}

void ReplayManager::save() {
    DataManager::save(m_sessions);
}

void ReplayManager::beginSession(
    int levelID,
    const std::string& levelName,
    bool practiceMode
) {
    endSession();

    Session session;
    session.id = m_nextID++;
    session.levelID = levelID;
    session.levelName = levelName;
    session.practiceMode = practiceMode;
    session.startedAt = getTimestamp();
    m_sessions.push_back(std::move(session));
    m_activeSession = m_sessions.size() - 1;
    m_activeAttempt.reset();
    m_saveAccumulator = 0.f;
    save();
}

// Begin attempt
void ReplayManager::beginAttempt() {
    if (!m_activeSession) {
        return;
    }
    if (m_activeAttempt) {
        finishAttempt(
            AttemptEnd::Restart,
            0.f
        );
    }
    auto& session = m_sessions[*m_activeSession];
    Attempt attempt;
    attempt.id = m_nextID++;
    attempt.startedAt = getTimestamp();
    session.attempts.push_back(attempt);
    m_activeAttempt = session.attempts.size() - 1;
    m_saveAccumulator = 0.f;
    save();
}

// Update active attempt
void ReplayManager::updateAttempt(
    float dt,
    float progress
) {
    log::info(
    "[Replay Studio] TRACKER | dt={} | progress={}",
    dt,
    progress
 );
    if (!m_activeSession || !m_activeAttempt) {
        return;
    }
    auto& attempt =
        m_sessions[*m_activeSession]
            .attempts[*m_activeAttempt];
    const float delta = safeDelta(dt);
    attempt.duration += delta;
    attempt.progress = std::max(
        attempt.progress,
        clampProgress(progress)
    );
    m_saveAccumulator += delta;
    if (m_saveAccumulator >= SAVE_INTERVAL) {
        // Preserve the remaining time instead of
        // discarding it after every save.
        m_saveAccumulator = std::fmod(
            m_saveAccumulator,
            SAVE_INTERVAL
        );
        save();
    }
}

// Finish active attempt
void ReplayManager::finishAttempt(
    AttemptEnd reason,
    float progress
) {
    if (!m_activeSession || !m_activeAttempt) {
        return;
    }
    auto& attempt =
        m_sessions[*m_activeSession]
            .attempts[*m_activeAttempt];
    attempt.progress = std::max(
        attempt.progress,
        clampProgress(progress)
    );
    attempt.endedAt = getTimestamp();
    attempt.endReason = reason;
    attempt.completed = reason == AttemptEnd::Completed;
    if (attempt.completed) {
        attempt.progress = 100.f;
    }
    m_activeAttempt.reset();
    m_saveAccumulator = 0.f;
    save();
}

// End session
void ReplayManager::endSession() {
    if (!m_activeSession) {
        return;
    }

    // Never leave an attempt unfinished.
    if (m_activeAttempt) {
        finishAttempt(
            AttemptEnd::Quit,
            0.f
        );
    }
    auto& session = m_sessions[*m_activeSession];
    session.endedAt = getTimestamp();
    m_activeSession.reset();
    m_activeAttempt.reset();
    m_saveAccumulator = 0.f;
    save();
}

// Get sessions
const std::vector<Session>& ReplayManager::getSessions() const {
    return m_sessions;
}

// Active state
bool ReplayManager::hasActiveSession() const {
    return m_activeSession.has_value();
}

bool ReplayManager::hasActiveAttempt() const {
    return m_activeAttempt.has_value();
}

}
