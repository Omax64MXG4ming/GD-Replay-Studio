#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>

#include "../tracking/SessionTracker.hpp"

using namespace geode::prelude;
using namespace replay;
// bro, what he
class $modify(ReplayPlayLayer, PlayLayer) {

    // Gameplay initialization
    void setupHasCompleted() {
        PlayLayer::setupHasCompleted();

        if (!m_level) {
            return;
        }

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
 // nah, is best remplace
    void update(float dt) {
       PlayLayer::update(dt);
    auto& tracker = SessionTracker::get();
    if (!tracker.isActive()) {
        return;
    }
    float progress = getCurrentPercent();
    log::info(
        "[Replay Studio] UPDATE | dt={} | progress={}",
        dt,
        progress
    );
    tracker.tick(dt, progress);
   }

    void destroyPlayer(
        PlayerObject* player,
        GameObject* object
    ) {
        if (player &&
            (player == m_player1 || player == m_player2)) {
            SessionTracker::get().onDeath(
                getCurrentPercent()
            );
        }
        PlayLayer::destroyPlayer(
            player,
            object
        );
    }
    void resetLevel() {
        float progress = getCurrentPercent();
        PlayLayer::resetLevel();
        SessionTracker::get().onReset(progress);
    }
    
    void levelComplete() {
        SessionTracker::get().onComplete();
        PlayLayer::levelComplete();
    }

    void onQuit() {
        float progress = getCurrentPercent();
        SessionTracker::get().stop(progress);
        PlayLayer::onQuit();
    }
};
