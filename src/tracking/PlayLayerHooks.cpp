#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>

#include "../tracking/SessionTracker.hpp"

using namespace geode::prelude;
using namespace replay;
// Mauys Bro, he
class $modify(ReplayPlayLayer, PlayLayer) {
    // GAMEPLAY INITIALIZATION
    void setupHasCompleted() {
        PlayLayer::setupHasCompleted();
        if (!m_level)
            return;
        int levelID = m_level->m_levelID.value();
        std::string levelName =
            m_level->m_levelName;
        bool practiceMode = m_isPracticeMode;

        SessionTracker::get().start(
            levelID,
            levelName,
            practiceMode
        );

        log::info(
            "[Replay Studio] Started session: {} ({})",
            levelName,
            practiceMode ? "Practice" : "Normal"
        );
        }
    // GAMEPLAY UPDATE
    void update(float dt) {
        PlayLayer::update(dt);
        auto& tracker = SessionTracker::get();
        if (!tracker.isActive())
            return;
        tracker.tick(
            dt,
            getCurrentPercent()
        );
    }
    // PLAYER DEATH
    void destroyPlayer(
        PlayerObject* player,
        GameObject* object
    ) {
        auto* target = player ? player : m_player1;
        if (target == m_player1 || target == m_player2) {
            SessionTracker::get().onDeath(
                getCurrentPercent()
            );
        }

        PlayLayer::destroyPlayer(player, object);
    }
    // LEVEL RESET
    void resetLevel() {
        float progress = getCurrentPercent();

        PlayLayer::resetLevel();

        SessionTracker::get().onReset(progress);
    }
    // LEVEL COMPLETION
    void levelComplete() {
        SessionTracker::get().onComplete();

        PlayLayer::levelComplete();
    }
    // EXIT LEVEL
    void onQuit() {
        float progress = getCurrentPercent();

        SessionTracker::get().stop(progress);

        PlayLayer::onQuit();
    }
};
