#pragma once

#include <string>
#include <vector>
#include "app.h"
#include "image.h"

namespace qlocktoo {
// Scrolls a text once from right to left, then switches back to the clock.
class Marquee : public App {
   public:
    static constexpr uint16_t SLOW_STEP_MS = 500;
    static constexpr uint16_t MEDIUM_STEP_MS = 200;
    static constexpr uint16_t FAST_STEP_MS = 100;
    static constexpr uint16_t VERYFAST_STEP_MS = 50;

    // Called from the web server; the next Marquee app started picks it up.
    static void configure(const std::string &text, HsbColor color, uint16_t stepMs);

   private:
    std::vector<uint8_t> columns;
    HsbColor color = HsbColor(0, 0, 0);
    uint16_t stepMs = SLOW_STEP_MS;
    size_t step = 0;
    uint32_t lastStepMs = 0;
    bool finished = false;

    void render();

   protected:
    void setup() override;
    void loop() override;

   public:
    Marquee() : App() {}
    std::string name() override;
};
}
