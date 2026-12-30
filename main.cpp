
#include <Geode/Geode.hpp>
#include <Geode/modify/MenuLayer.hpp>

using namespace geode::prelude;

class AdaptiveBot {
public:
    static bool enabled;
    static int difficulty;

    static float getAccuracy() {
        switch (difficulty) {
            case 0: return 100.0f;
            case 1: return 99.9f;
            case 2: return 99.5f;
            case 3: return 98.5f;
            case 4: return 97.0f;
            case 5: return 95.0f;
            case 6: return 92.0f;
            case 7: return 88.0f;
            case 8: return 82.0f;
            case 9: return 75.0f;
            case 10: return 65.0f;
            default: return 95.0f;
        }
    }

    static const char* getDifficultyName() {
        static const char* names[] = {
            "Auto", "Easy", "Normal", "Hard",
            "Harder", "Insane", "Easy Demon",
            "Medium Demon", "Hard Demon",
            "Insane Demon", "Extreme Demon"
        };

        return names[difficulty];
    }
};

bool AdaptiveBot::enabled = false;
int AdaptiveBot::difficulty = 2;

class $modify(MenuLayer) {
    bool init() {
        if (!MenuLayer::init())
            return false;

        auto sprite = CCLabelBMFont::create(
            "BOT", "bigFont.fnt"
        );

        auto button = CCMenuItemSpriteExtra::create(
            sprite,
            this,
            menu_selector(MenuLayer::onAdaptiveBot)
        );

        auto menu = CCMenu::create();
        menu->addChild(button);
        menu->setPosition(
            CCDirector::sharedDirector()
                ->getWinSize().width - 35,
            100
        );

        this->addChild(menu);

        return true;
    }

    void onAdaptiveBot(CCObject*) {
        AdaptiveBot::enabled = !AdaptiveBot::enabled;

        std::string status =
            AdaptiveBot::enabled ? "ON" : "OFF";

        std::string message =
            "Auto Bot: " + status +
            "\nDifficulty: " +
            AdaptiveBot::getDifficultyName() +
            "\nTarget Accuracy: " +
            std::to_string(AdaptiveBot::getAccuracy()) +
            "%\n\nControl panel initialized. "
            "Automatic gameplay is not implemented yet.";

        FLAlertLayer::create(
            "AdaptiveReplayBot",
            message,
            "OK"
        )->show();
    }
};

$on_mod(Loaded) {
    log::info("AdaptiveReplayBot v1.1 loaded");
}
