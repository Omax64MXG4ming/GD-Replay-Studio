#include "ReplayManager.hpp"

#include <algorithm>
#include <chrono>

namespace replay {
// ññññññ , Ese, que Sera de esto / Ni idea 😶
namespace {

uint64_t getTimestamp() {
    using namespace std::chrono;

    return duration_cast<milliseconds>(
        system_clock::now().time_since_epoch()
    ).count();
 }

float clampProgress(float progress) {
    return std::clamp(progress, 0.f, 100.f);
 }

 }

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
    save();
 }

void ReplayManager::beginAttempt() {
    if (!m_activeSession)
        return;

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
    save();
    m_saveAccumulator = 0.f;
 }

void ReplayManager::updateAttempt(
    float dt,
    float progress
) {
    if (!m_activeSession || !m_activeAttempt)
        return;

    auto& attempt =
        m_sessions[*m_activeSession]
            .attempts[*m_activeAttempt];

    attempt.duration += std::max(0.f, dt);

    attempt.progress = std::max(
        attempt.progress,
        clampProgress(progress)
    );
    
    m_saveAccumulator += std::max(0.f, dt);
    if (m_saveAccumulator >= SAVE_INTERVAL) {
    m_saveAccumulator = 0.f;
    save();
  }
 }

void ReplayManager::finishAttempt(
    AttemptEnd reason,
    float progress
) {
    if (!m_activeSession || !m_activeAttempt)
        return;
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
    if (attempt.completed)
        attempt.progress = 100.f;
    m_activeAttempt.reset();
    save();
}

void ReplayManager::endSession() {
    if (!m_activeSession)
    return;
  
    auto& session = m_sessions[*m_activeSession];
    session.endedAt = getTimestamp();
    m_activeSession.reset();
    m_activeAttempt.reset();

    save();
    }

const std::vector<Session>& ReplayManager::getSessions() const {
    return m_sessions;
    }

bool ReplayManager::hasActiveSession() const {
    return m_activeSession.has_value();
    }

bool ReplayManager::hasActiveAttempt() const {
    return m_activeAttempt.has_value();
    }
}
