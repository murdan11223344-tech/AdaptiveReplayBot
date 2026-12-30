
#include <Geode/Geode.hpp>

using namespace geode::prelude;

class AdaptiveBot {
public:
    static bool enabled;

    static float getAccuracy(int difficulty) {
        switch (difficulty) {
            case 0: return 1.000f;
            case 1: return 0.999f;
            case 2: return 0.995f;
            case 3: return 0.985f;
            case 4: return 0.970f;
            case 5: return 0.950f;
            case 6: return 0.920f;
            case 7: return 0.880f;
            case 8: return 0.820f;
            case 9: return 0.750f;
            case 10: return 0.650f;
            default: return 0.950f;
        }
    }

    static void toggle() {
        enabled = !enabled;

        log::info(
            "Auto Bot: {}",
            enabled ? "ON" : "OFF"
        );
    }
};

bool AdaptiveBot::enabled = false;

$on_mod(Loaded) {
    log::info("========================");
    log::info("AdaptiveReplayBot");
    log::info("Geometry Dash 2.2091");
    log::info("Bot Core Initialized");
    log::info("========================");
}
