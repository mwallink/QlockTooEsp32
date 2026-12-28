#pragma once

#include <stdint.h>

enum MatrixMode { RIGHT_TO_LEFT, LEFT_TO_RIGHT, FREESTYLE_RICK };

namespace qlocktoo {
namespace matrixmapping {

constexpr uint8_t WIDTH = 11;
constexpr uint8_t HEIGHT = 10;

constexpr uint8_t FREESTYLE_LEDS[WIDTH][HEIGHT] = {
    {73, 80, 102, 96, 58, 51, 22, 7, 30, 0},
    {81, 66, 65, 88, 89, 15, 14, 44, 43, 37},
    {72, 103, 82, 59, 95, 21, 50, 29, 6, 38},
    {74, 79, 101, 97, 57, 52, 23, 8, 31, 1},
    {104, 67, 64, 87, 90, 16, 13, 45, 42, 36},
    {71, 109, 83, 60, 94, 20, 49, 28, 5, 39},
    {75, 78, 100, 98, 56, 53, 24, 9, 32, 2},
    {105, 68, 63, 86, 91, 17, 12, 46, 41, 35},
    {70, 108, 84, 61, 93, 19, 48, 27, 4, 40},
    {76, 77, 107, 99, 55, 54, 25, 10, 33, 3},
    {106, 69, 62, 85, 92, 18, 11, 47, 26, 34}
};

// Coordinates are 1-based, with the origin at the lower left.
constexpr uint16_t ledIndex(MatrixMode mode, uint16_t x, uint16_t y) {
    return mode == FREESTYLE_RICK
        ? FREESTYLE_LEDS[x - 1][y - 1]
        : mode == RIGHT_TO_LEFT
            ? (HEIGHT - y) * WIDTH + WIDTH - x
            : (x - 1) * HEIGHT + y - 1;
}

}
}
