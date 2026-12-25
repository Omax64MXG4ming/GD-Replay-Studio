#include <Geode/Geode.hpp>
#include <Geode/modify/MenuLayer.hpp>

using namespace geode::prelude;
class $modify(ReplayMenuLayer, MenuLayer) {
 // try bool, wft, i dont setup it on my local workspace
    bool init() {
        if (!MenuLayer::init())
            return false;

        auto label = CCLabelBMFont::create(
            "REPLAY STUDIO",
            "bigFont.fnt"
        );

        if (!label)
            return true;

        auto button = CCMenuItemSpriteExtra::create(
            label,
            this,
            menu_selector(ReplayMenuLayer::onReplayStudio)
        );

        auto menu = CCMenu::createWithItem(button);
        auto size = CCDirector::sharedDirector()->getWinSize();

        menu->setPosition({
            size.width - 85.f,
            size.height - 85.f
        });

        this->addChild(menu, 100);
        return true;
    }

    void onReplayStudio(CCObject*) {
        FLAlertLayer::create(
            "GD Replay Studio",
            "Welcome to GD Replay Studio!",
            "Continue"
        )->show();
    }
};
