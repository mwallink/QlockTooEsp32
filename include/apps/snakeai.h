#pragma once

#include <array>
#include <cstddef>
#include <cstdint>
#include <deque>

namespace qlocktoo {
namespace snakeai {
constexpr uint8_t WIDTH = 11;
constexpr uint8_t HEIGHT = 10;
constexpr size_t CELL_COUNT = WIDTH * HEIGHT;
constexpr uint8_t NO_CELL = 0xFF;
static_assert(HEIGHT % 2 == 0, "The cycle below needs an even number of rows");

using Cell = uint8_t;
// Front is the head, back is the tail.
using Body = std::deque<Cell>;
using Grid = std::array<uint8_t, CELL_COUNT>;

inline uint8_t neighbours(Cell cell, Cell out[4]) {
    uint8_t x = cell % WIDTH, y = cell / WIDTH, count = 0;
    if (x > 0) out[count++] = cell - 1;
    if (x + 1 < WIDTH) out[count++] = cell + 1;
    if (y > 0) out[count++] = cell - WIDTH;
    if (y + 1 < HEIGHT) out[count++] = cell + WIDTH;
    return count;
}

// Position of every cell on a closed path visiting the whole board: row 0 left to right, then rows 1..9
// zig-zag over columns 1..10, and finally back down column 0.
inline const Grid &cycleOrder() {
    static const Grid order = [] {
        Grid result{};
        uint8_t position = 0;
        for (uint8_t x = 0; x < WIDTH; x++) result[x] = position++;
        for (uint8_t y = 1; y < HEIGHT; y++) {
            for (uint8_t i = 1; i < WIDTH; i++) {
                uint8_t x = y % 2 ? WIDTH - i : i;
                result[y * WIDTH + x] = position++;
            }
        }
        for (uint8_t y = HEIGHT - 1; y > 0; y--) result[y * WIDTH] = position++;
        return result;
    }();
    return order;
}

inline size_t cycleDistance(Cell from, Cell to) {
    const Grid &order = cycleOrder();
    return (order[to] + CELL_COUNT - order[from]) % CELL_COUNT;
}

// A snake lying along the cycle, which chooseMove relies on; the head is at cycle position headPosition.
inline Body startBody(size_t length, uint8_t headPosition) {
    const Grid &order = cycleOrder();
    Body body;
    for (size_t i = 0; i < length; i++) {
        uint8_t position = (headPosition + CELL_COUNT - i) % CELL_COUNT;
        for (Cell cell = 0; cell < CELL_COUNT; cell++) {
            if (order[cell] == position) body.push_back(cell);
        }
    }
    return body;
}

// Next head cell. The snake follows the cycle, which can never trap it, but cuts across towards
// the food whenever the skipped part of the cycle lies safely ahead of its tail.
inline Cell chooseMove(const Body &body, Cell food) {
    Cell head = body.front();
    size_t length = body.size();
    if (length >= CELL_COUNT) return NO_CELL;

    size_t toFood = cycleDistance(head, food);
    size_t toTail = length > 1 ? cycleDistance(head, body.back()) : CELL_COUNT;
    size_t emptyCells = CELL_COUNT - length - 1;

    long allowed = (long)toTail - (long)length - 3;
    if (emptyCells < CELL_COUNT / 2) {
        allowed = 0;
    } else if (toFood < toTail) {
        allowed -= 1;
        if ((toTail - toFood) * 4 > emptyCells) allowed -= 10;
    }
    if (allowed > (long)toFood) allowed = toFood;
    if (allowed < 0) allowed = 0;

    Cell options[4], best = NO_CELL;
    size_t bestDistance = 0;
    for (uint8_t i = 0, n = neighbours(head, options); i < n; i++) {
        size_t distance = cycleDistance(head, options[i]);
        bool following = distance == 1;
        if ((following || (long)distance <= allowed) && distance > bestDistance) {
            bestDistance = distance;
            best = options[i];
        }
    }
    return best;
}
}
}