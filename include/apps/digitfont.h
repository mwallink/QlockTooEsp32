#pragma once

#include <cstdint>

namespace qlocktoo {
namespace digitfont {
constexpr int WIDTH = 4;
constexpr int HEIGHT = 7;

// Top row first; the highest of the WIDTH bits is the leftmost column.
constexpr uint8_t DIGITS[10][HEIGHT] = {
    {0b0110, 0b1001, 0b1001, 0b1001, 0b1001, 0b1001, 0b0110},
    {0b0010, 0b0110, 0b0010, 0b0010, 0b0010, 0b0010, 0b0111},
    {0b0110, 0b1001, 0b0001, 0b0010, 0b0100, 0b1000, 0b1111},
    {0b0110, 0b1001, 0b0001, 0b0110, 0b0001, 0b1001, 0b0110},
    {0b0001, 0b0011, 0b0101, 0b1001, 0b1111, 0b0001, 0b0001},
    {0b1111, 0b1000, 0b1110, 0b0001, 0b0001, 0b1001, 0b0110},
    {0b0110, 0b1000, 0b1000, 0b1110, 0b1001, 0b1001, 0b0110},
    {0b1111, 0b0001, 0b0010, 0b0010, 0b0100, 0b0100, 0b0100},
    {0b0110, 0b1001, 0b1001, 0b0110, 0b1001, 0b1001, 0b0110},
    {0b0110, 0b1001, 0b1001, 0b0111, 0b0001, 0b0001, 0b0110},
};

template <typename ImageType, typename ColorType>
void drawDigit(ImageType &image, int digit, int left, int bottom, ColorType color) {
    for (int row = 0; row < HEIGHT; row++) {
        for (int column = 0; column < WIDTH; column++) {
            if (DIGITS[digit][row] & (1 << (WIDTH - 1 - column))) {
                image.setColor({static_cast<uint8_t>(left + column), static_cast<uint8_t>(bottom + HEIGHT - 1 - row)}, color);
            }
        }
    }
}
}
}
