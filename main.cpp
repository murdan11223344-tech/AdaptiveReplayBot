
#include <Geode/Geode.hpp>
#include <Geode/modify/MenuLayer.hpp>
#include <Geode/modify/PlayLayer.hpp>

using namespace geode::prelude;

class AdaptiveBot {
public:
    static bool enabled;
    static int difficulty;
    static float accuracy;

    static void detectDifficulty(GJGameLevel* level) {
        if (!level) {
            difficulty = -1;
            accuracy = 95.0f;
            return;
        }

        if (level->m_auto) {
            difficulty = 0;
        }
        else if (level->m_demon) {
            difficulty = 6 + level->m_demonDifficulty;

            if (difficulty < 6 || difficulty > 10)
                difficulty = 6;
        }
        else {
            difficulty = static_cast<int>(
                level->getAverageDifficulty()
            );

            if (difficulty < 1 || difficulty > 5)
                difficulty = -1;
        }

        accuracy = getAccuracy();
    }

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

    static const char* getName() {
        switch (difficulty) {
            case 0: return "Auto";
            case 1: return "Easy";
            case 2: return "Normal";
            case 3: return "Hard";
            case 4: return "Harder";
            case 5: return "Insane";
            case 6: return "Easy Demon";
            case 7: return "Medium Demon";
            case 8: return "Hard Demon";
            case 9: return "Insane Demon";
            case 10: return "Extreme Demon";
            default: return "Unrated";
        }
    }

    static void toggle() {
        enabled = !enabled;
    }
};

bool AdaptiveBot::enabled = false;
int AdaptiveBot::difficulty = -1;
float AdaptiveBot::accuracy = 95.0f;


// Detect difficulty when a level starts
class $modify(AdaptivePlayLayer, PlayLayer) {

    bool init(
        GJGameLevel* level,
        bool useReplay,
        bool dontCreateObjects
    ) {
        if (!PlayLayer::init(
            level,
            useReplay,
            dontCreateObjects
        )) {
            return false;
        }

        AdaptiveBot::detectDifficulty(level);

        log::info(
            "Level Difficulty: {}",
            AdaptiveBot::getName()
        );

        log::info(
            "Target Accuracy: {}%",
            AdaptiveBot::accuracy
        );

        return true;
    }
};


// Main menu button
class $modify(AdaptiveMenuLayer, MenuLayer) {

    bool init() {
        if (!MenuLayer::init())
            return false;

        auto label = CCLabelBMFont::create(
            "BOT", "bigFont.fnt"
        );

        auto button = CCMenuItemSpriteExtra::create(
            label,
            this,
            menu_selector(
                AdaptiveMenuLayer::onAdaptiveBot
            )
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

        std::string message =
            std::string("Status: ") +
            (AdaptiveBot::enabled ? "ON" : "OFF") +
            "\nDifficulty: " +
            AdaptiveBot::getName() +
            "\nTarget Accuracy: " +
            std::to_string(AdaptiveBot::accuracy) +
            "%";

        FLAlertLayer::create(
            "AdaptiveReplayBot",
            message,
            "OK"
        )->show();
    }
};


$on_mod(Loaded) {
    log::info("AdaptiveReplayBot v1.2 loaded");
}
