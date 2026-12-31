#include "apps/countdown.h"
#include <sys/time.h>
#include <time.h>
#include "apps/digitfont.h"
#include "configservice.h"
#include "display.h"
#include "image.h"

using namespace qlocktoo;

extern QueueHandle_t xChangeAppQueue;

namespace {
constexpr int32_t COUNTDOWN_MS = 60 * 1000;
constexpr int DIGIT_BOTTOM_ROW = 2;
}

std::string Countdown::name() {
    return "Countdown";
}

// Started during the last minute of the year, the countdown continues from the wall clock so it ends exactly at midnight.
void Countdown::setup() {
    Display::begin();
    Display::clear();
    Display::show();

    struct timeval now;
    gettimeofday(&now, nullptr);
    struct tm local;
    localtime_r(&now.tv_sec, &local);
    if (local.tm_hour == 23 && local.tm_min == 59) {
        startOffsetMs = local.tm_sec * 1000 + now.tv_usec / 1000;
    }
    startMs = millis();
}

void Countdown::loop() {
    if (!finished) {
        int32_t remainingMs = COUNTDOWN_MS - startOffsetMs - (int32_t)(millis() - startMs);
        if (remainingMs <= 0) {
            finish();
        } else {
            int number = (remainingMs + 999) / 1000;
            if (number != shownNumber) showNumber(number);
        }
    }
    delay(30);
}

void Countdown::showNumber(int number) {
    shownNumber = number;
    HsbColor color = ConfigService::CONFIG.clockConfig.colorWords;
    Image image;
    if (number >= 10) {
        digitfont::drawDigit(image, number / 10, 2, DIGIT_BOTTOM_ROW, color);
        digitfont::drawDigit(image, number % 10, 2 + digitfont::WIDTH + 1, DIGIT_BOTTOM_ROW, color);
    } else {
        digitfont::drawDigit(image, number, (Display::WIDTH - digitfont::WIDTH) / 2 + 1, DIGIT_BOTTOM_ROW, color);
    }
    Display::drawImage(image);
    Display::show();
}

void Countdown::finish() {
    finished = true;
    ESP_LOGI(LOG_TAG, "Countdown finished");
    AmbientConfig &ambient = ConfigService::AMBIENT;
    ambient.mode = AmbientMode::TWINKLE;
    ambient.twinkleIntensity = 10;
    ambient.twinkleSpeed = 10;
    ambient.twinkleBrightness = 10;
    ConfigService::saveEventually();

    Mode clock = Mode::Clock;
    xQueueOverwrite(xChangeAppQueue, &clock);
}
