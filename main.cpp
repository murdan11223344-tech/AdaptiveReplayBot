#include <Geode/Geode.hpp>
#include <Geode/modify/MenuLayer.hpp>

using namespace geode::prelude;

class AdaptiveBot {
public:
    static bool enabled;

    static void toggle() {
        enabled = !enabled;
    }
};

bool AdaptiveBot::enabled = false;

class $modify(AdaptiveMenuLayer, MenuLayer) {

    bool init() {
        if (!MenuLayer::init())
            return false;

        auto label = CCLabelBMFont::create(
            "BOT", "bigFont.fnt"
        );

        if (!label)
            return true;

        auto button = CCMenuItemSpriteExtra::create(
            label,
            this,
            menu_selector(AdaptiveMenuLayer::onAdaptiveBot)
        );

        auto menu = CCMenu::create();
        menu->addChild(button);

        auto size = CCDirector::sharedDirector()
            ->getWinSize();

        menu->setPosition(
            size.width - 45.0f,
            100.0f
        );

        this->addChild(menu);

        return true;
    }

    void onAdaptiveBot(CCObject*) {
        AdaptiveBot::toggle();

        auto status = AdaptiveBot::enabled
            ? "ON" : "OFF";

        FLAlertLayer::create(
            "AdaptiveReplayBot",
            status,
            "OK"
        )->show();
    }
};

$on_mod(Loaded) {
    log::info("AdaptiveReplayBot loaded!");
}
