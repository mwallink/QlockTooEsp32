#pragma once

#include <cstdint>

namespace qlocktoo {
namespace timerlogic {
constexpr uint32_t MAX_SECONDS = 39 * 60;
constexpr uint32_t FLASH_INTERVAL_MS = 500;
constexpr uint32_t FLASH_COUNT = 10;
constexpr uint8_t PERIMETER_LEDS = 38;

struct Position {
    uint8_t x;
    uint8_t y;
};

inline bool validDuration(int seconds) {
    return seconds >= 1 && seconds <= static_cast<int>(MAX_SECONDS);
}

inline Position perimeterPosition(uint8_t index) {
    if (index != 0) index = PERIMETER_LEDS - index;
    if (index < 10) return {1, static_cast<uint8_t>(index + 1)};
    if (index < 20) return {static_cast<uint8_t>(index - 8), 10};
    if (index < 29) return {11, static_cast<uint8_t>(29 - index)};
    return {static_cast<uint8_t>(39 - index), 1};
}

inline uint32_t remainingSeconds(uint32_t now, uint32_t start, uint32_t durationSeconds) {
    const uint32_t elapsed = now - start;
    const uint32_t durationMs = durationSeconds * 1000;
    if (elapsed >= durationMs) return 0;
    return (durationMs - elapsed + 999) / 1000;
}

inline uint8_t futureMinutes(uint32_t seconds) {
    return seconds ? (seconds - 1) / 60 : 0;
}

inline uint8_t currentMinuteSeconds(uint32_t seconds) {
    return seconds ? (seconds - 1) % 60 + 1 : 0;
}

inline bool flashVisible(uint32_t flashElapsedMs) {
    return (flashElapsedMs / FLASH_INTERVAL_MS) % 2 == 0;
}
}
}
