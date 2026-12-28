#include "display.h"
#include "configservice.h"
#include "matrixmapping.h"
#include <NeoPixelBrightnessBus.h>

#ifdef BOARD_QLOCKTOO
#include "settings.h"
static_assert(MATRIX_MODE == RIGHT_TO_LEFT || MATRIX_MODE == LEFT_TO_RIGHT || MATRIX_MODE == FREESTYLE_RICK,
              "Unsupported matrix mode");
#endif

#ifndef _swap_int16_t
#define _swap_int16_t(a, b) \
    {                       \
        int16_t t = a;      \
        a = b;              \
        b = t;              \
    }
#endif

namespace qlocktoo {
    // x and y are 1-based, origin at the lower left corner.
    static uint16_t getLedByCoordinate(uint16_t x, uint16_t y) {
#ifdef BOARD_FREESTYLE
        return matrixmapping::ledIndex(FREESTYLE_RICK, x, y);
#endif
#ifdef BOARD_WS2811
        x--;
        y--;
        if (y % 2 == 0) {
            return (Display::HEIGHT - y) * Display::WIDTH - x - 1;
        } else {
            return (Display::HEIGHT - 1 - y) * Display::WIDTH + x;
        }
#endif
#ifdef BOARD_QLOCKTOO
        return matrixmapping::ledIndex(MATRIX_MODE, x, y);
#endif
    }
    
    NeoPixelBus<COLOR_FEATURE, NEOPIXEL_METHOD> Display::realDisplay(LEDS_IN_LEDSTRIP, LEDSTRIP_PIN);
    bool Display::initialized = false;
    float Display::dimFactor = 1.0f;

    void Display::begin() {
        if (!initialized) {
            RgbColor initColor(2, 2, 0);
            realDisplay.Begin();
            realDisplay.ClearTo(initColor);
            realDisplay.Show();
            initialized = true;

#ifdef BOARD_FREESTYLE
            /**
             * 'Freestyle' hardware layout has non-addressable led's indicating 1 to 4 minutes after the displayed text.
             */
            pinMode(MINUTE_1_PIN, OUTPUT);
            pinMode(MINUTE_2_PIN, OUTPUT);
            pinMode(MINUTE_3_PIN, OUTPUT);
            pinMode(MINUTE_4_PIN, OUTPUT);
            digitalWrite(MINUTE_1_PIN, LOW);
            digitalWrite(MINUTE_2_PIN, LOW);
            digitalWrite(MINUTE_3_PIN, LOW);
            digitalWrite(MINUTE_4_PIN, LOW);
#endif            
        }
    }

    void Display::drawPixel(int16_t x, int16_t y, NeoGrbwFeature::ColorObject c) {
        drawPixel(getLedByCoordinate(x, y), c);
    };

    void Display::drawPixel(int16_t index, NeoGrbwFeature::ColorObject c) {
#ifdef BOARD_WS2811
        realDisplay.SetPixelColor(index, RgbColor(
            max(c.R, c.W) / 4 * dimFactor,
            max(c.G, c.W) / 4 * dimFactor,
            max(c.B, c.W) / 4 * dimFactor
        ));
#else
#ifdef BOARD_QLOCKTOO
        if (c.W == 0 && c.R == c.G && c.G == c.B) {
            realDisplay.SetPixelColor(index, RgbwColor(0, 0, 0, c.R * dimFactor));
            return;
        }
#endif
        realDisplay.SetPixelColor(index, RgbwColor(c.R * dimFactor, c.G * dimFactor, c.B * dimFactor, c.W * dimFactor));
#endif
    }

    void Display::drawLine(int16_t x0, int16_t y0, int16_t x1, int16_t y1, NeoGrbwFeature::ColorObject color) {
        int16_t steep = abs(y1 - y0) > abs(x1 - x0);
        if (steep) {
            _swap_int16_t(x0, y0);
            _swap_int16_t(x1, y1);
        }

        if (x0 > x1) {
            _swap_int16_t(x0, x1);
            _swap_int16_t(y0, y1);
        }

        int16_t dx, dy;
        dx = x1 - x0;
        dy = abs(y1 - y0);

        int16_t err = dx / 2;
        int16_t ystep;

        if (y0 < y1) {
            ystep = 1;
        } else {
            ystep = -1;
        }

        for (; x0 <= x1; x0++) {
            if (steep) {
                drawPixel(y0, x0, color);
            } else {
                drawPixel(x0, y0, color);
            }
            err -= dy;
            if (err < 0) {
                y0 += ystep;
                err += dx;
            }
        }
    }

    void Display::drawImage(Image &image) {
        for (uint8_t y = 1; y <= Display::HEIGHT; y++) {
            for (uint8_t x = 1; x <= Display::WIDTH; x++) {
                drawPixel(x, y, image.getColor({ x, y }));
            }
        }
    }

    void Display::writeMinute1(boolean enabled) {
        #ifdef BOARD_FREESTYLE
        digitalWrite(MINUTE_1_PIN, enabled);
        #endif
        #ifdef BOARD_WS2811
        drawPixel(HEIGHT*WIDTH + 0, HsbColor(0.0f, 0.0f, enabled ? (float)getbrightness() / 255.0f : 0.0f));
        #endif
        #ifdef BOARD_QLOCKTOO
        drawPixel(113, enabled ? ConfigService::MINUTE_COLOR : HsbColor(0.0f, 0.0f, 0.0f));
        #endif
    }

    void Display::writeMinute2(boolean enabled) {
        #ifdef BOARD_FREESTYLE
        digitalWrite(MINUTE_2_PIN, enabled);
        #endif
        #ifdef BOARD_WS2811
        drawPixel(HEIGHT*WIDTH + 1, HsbColor(0.0f, 0.0f, enabled ? (float)getbrightness() / 255.0f : 0.0f));
        #endif
        #ifdef BOARD_QLOCKTOO
        drawPixel(112, enabled ? ConfigService::MINUTE_COLOR : HsbColor(0.0f, 0.0f, 0.0f));
        #endif
    }

    void Display::writeMinute3(boolean enabled) {
        #ifdef BOARD_FREESTYLE
        digitalWrite(MINUTE_3_PIN, enabled);
        #endif
        #ifdef BOARD_WS2811
        drawPixel(HEIGHT*WIDTH + 2, HsbColor(0.0f, 0.0f, enabled ? (float)getbrightness() / 255.0f : 0.0f));
        #endif
        #ifdef BOARD_QLOCKTOO
        drawPixel(111, enabled ? ConfigService::MINUTE_COLOR : HsbColor(0.0f, 0.0f, 0.0f));
        #endif
    }

    void Display::writeMinute4(boolean enabled) {
        #ifdef BOARD_FREESTYLE
        digitalWrite(MINUTE_4_PIN, enabled);
        #endif
        #ifdef BOARD_WS2811
        drawPixel(HEIGHT*WIDTH + 3, HsbColor(0.0f, 0.0f, enabled ? (float)getbrightness() / 255.0f : 0.0f));
        #endif
        #ifdef BOARD_QLOCKTOO
        drawPixel(110, enabled ? ConfigService::MINUTE_COLOR : HsbColor(0.0f, 0.0f, 0.0f));
        #endif
    }
}