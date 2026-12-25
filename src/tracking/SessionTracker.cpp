#include "SessionTracker.hpp"
namespace replay {
// bro what
SessionTracker& SessionTracker::get() {
    static SessionTracker instance;
    return instance;
}

void SessionTracker::start(
    int levelID,
    const std::string& levelName,
    bool practiceMode
) {
    // Close a previous session if one is still active.
    if (m_active) {
        stop(0.f);
    }
    m_practiceMode = practiceMode;
    auto& manager = ReplayManager::get();
    manager.beginSession(
        levelID,
        levelName,
        practiceMode
    );
    manager.beginAttempt();
    m_active = manager.hasActiveSession();
    m_attemptActive = manager.hasActiveAttempt();
}

void SessionTracker::tick(
    float dt,
    float progress
) {
    if (!m_active || !m_attemptActive) {
        return;
    }
    ReplayManager::get().updateAttempt(
        dt,
        progress
    );
}

void SessionTracker::onDeath(float progress) {
    if (!m_active || !m_attemptActive) {
        return;
    }

    auto& manager = ReplayManager::get();
    manager.finishAttempt(
        AttemptEnd::Death,
        progress
    );
    m_attemptActive = false;
}

void SessionTracker::onReset(float progress) {
    if (!m_active) {
        return;
    }
    auto& manager = ReplayManager::get();
    // i dontb sure about this
    if (m_attemptActive) {
        manager.finishAttempt(
            AttemptEnd::Restart,
            progress
        );
    }
    manager.beginAttempt();
    m_attemptActive = manager.hasActiveAttempt();
}

void SessionTracker::onComplete() {
    if (!m_active) {
        return;
    }
    auto& manager = ReplayManager::get();
    if (m_attemptActive) {
        manager.finishAttempt(
            AttemptEnd::Completed,
            100.f
        );
    }

    manager.endSession();
    m_active = false;
    m_attemptActive = false;
}
void SessionTracker::stop(float progress) {
    if (!m_active) {
        return;
    }
    auto& manager = ReplayManager::get();
    if (m_attemptActive) {
        manager.finishAttempt(
            AttemptEnd::Quit,
            progress
        );
    }
    manager.endSession();
    m_active = false;
    m_attemptActive = false;
   }
bool SessionTracker::isActive() const {
    return m_active;
  }
bool SessionTracker::isPracticeMode() const {
    return m_practiceMode;
 }
// noup
}
