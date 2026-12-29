#include "apps/marquee.h"
#include <mutex>
#include "apps/marqueefont.h"
#include "display.h"

using namespace qlocktoo;

extern QueueHandle_t xChangeAppQueue;

namespace {
constexpr uint8_t BOTTOM_ROW = 2;
constexpr uint32_t FRAME_MS = 20;

std::mutex requestMutex;
std::string requestedText;
HsbColor requestedColor(0, 0, 0.5f);
uint16_t requestedStepMs = Marquee::SLOW_STEP_MS;
}

void Marquee::configure(const std::string &text, HsbColor color, uint16_t stepMs) {
    std::lock_guard<std::mutex> lock(requestMutex);
    requestedText = text;
    requestedColor = color;
    requestedStepMs = stepMs;
}

std::string Marquee::name() {
    return "Marquee";
}

void Marquee::setup() {
    {
        std::lock_guard<std::mutex> lock(requestMutex);
        columns = marqueefont::renderColumns(requestedText);
        color = requestedColor;
        stepMs = requestedStepMs;
    }
    step = 0;
    lastStepMs = millis();
    render();
}

// At step s the first text column is on screen column WIDTH + 1 - s; the text has left the
// display once its last column has passed column 1.
void Marquee::render() {
    Image frame;
    for (uint8_t x = 1; x <= Display::WIDTH; x++) {
        long index = (long)step - (Display::WIDTH + 1 - x);
        if (index < 0 || index >= (long)columns.size()) continue;
        uint8_t bits = columns[index];
        for (uint8_t row = 0; row < marqueefont::GLYPH_HEIGHT; row++) {
            if (bits & (1 << row)) frame.setColor({x, (uint8_t)(BOTTOM_ROW + marqueefont::GLYPH_HEIGHT - 1 - row)}, color);
        }
    }
    Display::drawImage(frame);
    Display::show();
}

void Marquee::loop() {
    if (!finished && millis() - lastStepMs >= stepMs) {
        lastStepMs += stepMs;
        step++;
        render();
        if (step >= columns.size() + Display::WIDTH) {
            finished = true;
            Mode clock = Mode::Clock;
            xQueueOverwrite(xChangeAppQueue, &clock);
        }
    }
    delay(FRAME_MS);
}
