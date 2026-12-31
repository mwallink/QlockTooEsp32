// Host test: g++ -std=c++17 test/timer_test.cpp && ./a.out
#include <cstdio>
#include <cstdint>
#include <set>
#include <utility>
#include "../include/apps/digitfont.h"
#include "../include/apps/timerlogic.h"

using namespace qlocktoo;

static int failures = 0;

static void check(bool condition, const char *message) {
    if (!condition) {
        std::printf("FAIL: %s\n", message);
        failures++;
    }
}

struct TestImage {
    struct Coordinate { uint8_t x, y; };
    std::set<std::pair<int, int>> pixels;
    void setColor(Coordinate coordinate, int) {
        pixels.insert({coordinate.x, coordinate.y});
    }
};

int main() {
    check(!timerlogic::validDuration(0) && !timerlogic::validDuration(-1), "reject non-positive duration");
    check(timerlogic::validDuration(1) && timerlogic::validDuration(2340), "accept duration boundaries");
    check(!timerlogic::validDuration(2341), "reject duration above 39:00");

    std::set<std::pair<int, int>> perimeter;
    for (uint8_t i = 0; i < timerlogic::PERIMETER_LEDS; i++) {
        const auto p = timerlogic::perimeterPosition(i);
        check(p.x >= 1 && p.x <= 11 && p.y >= 1 && p.y <= 10, "perimeter position in bounds");
        check(p.x == 1 || p.x == 11 || p.y == 1 || p.y == 10, "position is on perimeter");
        check(perimeter.insert({p.x, p.y}).second, "perimeter has no duplicates");
        if (i) {
            const auto previous = timerlogic::perimeterPosition(i - 1);
            int distance = (p.x > previous.x ? p.x - previous.x : previous.x - p.x)
                + (p.y > previous.y ? p.y - previous.y : previous.y - p.y);
            check(distance == 1, "perimeter positions are adjacent");
        }
    }
    check(timerlogic::perimeterPosition(0).x == 1 && timerlogic::perimeterPosition(0).y == 1, "perimeter starts bottom left");
    check(timerlogic::perimeterPosition(1).x == 2 && timerlogic::perimeterPosition(1).y == 1, "perimeter proceeds counterclockwise");
    check(timerlogic::perimeterPosition(37).x == 1 && timerlogic::perimeterPosition(37).y == 2, "perimeter ends next to start");
    check(perimeter.size() == 38, "all 38 perimeter LEDs are used");

    check(timerlogic::futureMinutes(320) == 5 && timerlogic::currentMinuteSeconds(320) == 20, "5:20 display");
    check(timerlogic::futureMinutes(300) == 4 && timerlogic::currentMinuteSeconds(300) == 60, "5:00 display");
    check(timerlogic::futureMinutes(1) == 0 && timerlogic::currentMinuteSeconds(1) == 1, "0:01 display");
    check(timerlogic::futureMinutes(2340) == 38 && timerlogic::currentMinuteSeconds(2340) == 60, "39:00 display");
    check(timerlogic::futureMinutes(0) == 0 && timerlogic::currentMinuteSeconds(0) == 0, "zero display");
    check(timerlogic::remainingSeconds(1000, 1000, 60) == 60, "initial time");
    check(timerlogic::remainingSeconds(1001, 1000, 60) == 60, "do not round down early");
    check(timerlogic::remainingSeconds(2000, 1000, 60) == 59, "one second elapsed");
    check(timerlogic::remainingSeconds(60999, 1000, 60) == 1, "last millisecond");
    check(timerlogic::remainingSeconds(61000, 1000, 60) == 0, "timer expires on time");
    check(timerlogic::remainingSeconds(499, UINT32_MAX - 500, 2) == 1, "millis wraparound");

    for (uint32_t phase = 0; phase < timerlogic::FLASH_COUNT * 2; phase++) {
        check(timerlogic::flashVisible(phase * timerlogic::FLASH_INTERVAL_MS) == (phase % 2 == 0), "flash alternates on and off");
    }

    for (int digit = 0; digit < 10; digit++) {
        TestImage image;
        digitfont::drawDigit(image, digit, 2, 2, 1);
        digitfont::drawDigit(image, digit, 7, 2, 1);
        check(!image.pixels.empty(), "digit is visible");
        for (const auto &pixel : image.pixels) {
            check(pixel.first >= 2 && pixel.first <= 10 && pixel.first != 6 &&
                  pixel.second >= 2 && pixel.second <= 8, "digits fit inside perimeter with one-column gap");
        }
    }

    if (failures) return 1;
    std::printf("timer: all checks passed\n");
    return 0;
}
