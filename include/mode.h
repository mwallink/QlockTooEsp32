#pragma once

namespace qlocktoo {

enum class Mode {
    WifiConnecting,
    WifiSetupRequired,
    OTAinProgress,
    Clock,
    Swirl,
    Ledtest,
    Countdown,
    MatrixRain,
    Fireworks,
    Plasma,
    Pong,
    Snake,
    Timer,
    Marquee,
    Image,
    Error
};

static const char *mode_str[] =
    { 
        "WifiConnecting", "WifiSetupRequired", "OTAinProgress", "Clock",
        "Swirl", "Ledtest", "Countdown",
        "MatrixRain", "Fireworks", "Plasma", "Pong", "Snake", "Timer", "Marquee", "Image", "Error"
    };

const char *modeToString(Mode mode);
}