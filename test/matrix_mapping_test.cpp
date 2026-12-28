#include "../include/matrixmapping.h"

using qlocktoo::matrixmapping::ledIndex;

constexpr bool coversEveryLed(MatrixMode mode) {
    bool seen[110] = {};
    for (uint16_t y = 1; y <= 10; ++y) {
        for (uint16_t x = 1; x <= 11; ++x) {
            const uint16_t index = ledIndex(mode, x, y);
            if (index >= 110 || seen[index]) return false;
            seen[index] = true;
        }
    }
    return true;
}

static_assert(ledIndex(RIGHT_TO_LEFT, 1, 10) == 10, "right-to-left top left");
static_assert(ledIndex(RIGHT_TO_LEFT, 11, 10) == 0, "right-to-left top right");
static_assert(ledIndex(RIGHT_TO_LEFT, 1, 1) == 109, "right-to-left bottom left");
static_assert(ledIndex(RIGHT_TO_LEFT, 11, 1) == 99, "right-to-left bottom right");
static_assert(ledIndex(LEFT_TO_RIGHT, 1, 10) == 9, "left-to-right top left");
static_assert(ledIndex(LEFT_TO_RIGHT, 11, 10) == 109, "left-to-right top right");
static_assert(ledIndex(LEFT_TO_RIGHT, 1, 1) == 0, "left-to-right bottom left");
static_assert(ledIndex(LEFT_TO_RIGHT, 11, 1) == 100, "left-to-right bottom right");
static_assert(ledIndex(LEFT_TO_RIGHT, 4, 2) == 31, "corrected left-to-right index");
static_assert(ledIndex(LEFT_TO_RIGHT, 5, 2) == 41, "corrected left-to-right index");
static_assert(ledIndex(LEFT_TO_RIGHT, 10, 2) == 91, "corrected left-to-right index");
static_assert(ledIndex(FREESTYLE_RICK, 1, 1) == 73, "freestyle bottom left");
static_assert(ledIndex(FREESTYLE_RICK, 11, 10) == 34, "freestyle top right");
static_assert(ledIndex(FREESTYLE_RICK, 6, 6) == 20, "freestyle interior");
static_assert(coversEveryLed(RIGHT_TO_LEFT), "right-to-left uses every LED once");
static_assert(coversEveryLed(LEFT_TO_RIGHT), "left-to-right uses every LED once");
static_assert(coversEveryLed(FREESTYLE_RICK), "freestyle uses every LED once");
