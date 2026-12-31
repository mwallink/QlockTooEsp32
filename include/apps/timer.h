#pragma once

#include <cstdint>
#include <string>
#include <NeoPixelBus.h>
#include "app.h"

namespace qlocktoo {
class Timer : public App {
   public:
    static void configure(uint32_t durationSeconds, HsbColor minuteColor, HsbColor secondColor);
    std::string name() override;

   protected:
    void setup() override;
    void loop() override;

   private:
    uint32_t durationSeconds = 0;
    HsbColor minuteColor = HsbColor(0, 0, 0);
    HsbColor secondColor = HsbColor(0, 0, 0);
    uint32_t startMs = 0;
    int lastNumber = -1;
    int lastMinutes = -1;
    bool lastVisible = false;
    bool finished = false;

    void render(uint8_t number, uint8_t minutes, bool visible);
};
}
