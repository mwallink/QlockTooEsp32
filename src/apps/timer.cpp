#include "apps/timer.h"
#include <mutex>
#include "apps/digitfont.h"
#include "apps/timerlogic.h"
#include "display.h"
#include "image.h"

using namespace qlocktoo;

extern QueueHandle_t xChangeAppQueue;

namespace {
std::mutex requestMutex;
uint32_t requestedDurationSeconds = 0;
HsbColor requestedMinuteColor(0, 0, 0);
HsbColor requestedSecondColor(0, 0, 0);
}

void Timer::configure(uint32_t durationSeconds, HsbColor minuteColor, HsbColor secondColor) {
    std::lock_guard<std::mutex> lock(requestMutex);
    requestedDurationSeconds = durationSeconds;
    requestedMinuteColor = minuteColor;
    requestedSecondColor = secondColor;
}

std::string Timer::name() {
    return "Timer";
}

void Timer::setup() {
    {
        std::lock_guard<std::mutex> lock(requestMutex);
        durationSeconds = requestedDurationSeconds;
        minuteColor = requestedMinuteColor;
        secondColor = requestedSecondColor;
    }
    Display::writeMinute1(false);
    Display::writeMinute2(false);
    Display::writeMinute3(false);
    Display::writeMinute4(false);
    startMs = millis();
}

void Timer::render(uint8_t number, uint8_t minutes, bool visible) {
    Image frame;
    for (uint8_t i = 0; i < minutes; i++) {
        const timerlogic::Position position = timerlogic::perimeterPosition(i);
        frame.setColor({position.x, position.y}, minuteColor);
    }
    if (visible) {
        digitfont::drawDigit(frame, number / 10, 2, 2, secondColor);
        digitfont::drawDigit(frame, number % 10, 7, 2, secondColor);
    }
    Display::drawImage(frame);
    Display::show();
    lastNumber = number;
    lastMinutes = minutes;
    lastVisible = visible;
}

void Timer::loop() {
    if (!finished) {
        const uint32_t now = millis();
        const uint32_t remaining = timerlogic::remainingSeconds(now, startMs, durationSeconds);
        const uint8_t number = timerlogic::currentMinuteSeconds(remaining);
        const uint8_t minutes = timerlogic::futureMinutes(remaining);
        bool visible = true;
        if (!remaining) {
            const uint32_t flashElapsed = now - startMs - durationSeconds * 1000;
            if (flashElapsed >= timerlogic::FLASH_COUNT * 2 * timerlogic::FLASH_INTERVAL_MS) {
                finished = true;
                Mode clock = Mode::Clock;
                // Preserve a newer mode request already waiting in the queue.
                xQueueSend(xChangeAppQueue, &clock, 0);
                return;
            }
            visible = timerlogic::flashVisible(flashElapsed);
        }
        if (number != lastNumber || minutes != lastMinutes || visible != lastVisible) render(number, minutes, visible);
    }
    delay(30);
}
