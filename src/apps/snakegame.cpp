#include "apps/snakegame.h"
#include <algorithm>
#include <math.h>
#include "display.h"
#include "image.h"
#include "transitions/random.h"

using namespace qlocktoo;
using namespace qlocktoo::snakeai;

static_assert(snakeai::WIDTH == Display::WIDTH && snakeai::HEIGHT == Display::HEIGHT, "Snake grid must match the display");

namespace {
constexpr float MAX_FRAME_SECONDS = 0.05f;
constexpr uint32_t FRAME_MS = 20;
constexpr float SLOW_STEP_SECONDS = 0.22f;
constexpr float FAST_STEP_SECONDS = 0.10f;
constexpr float GAME_OVER_SECONDS = 1.6f;
constexpr size_t START_LENGTH = 3;
constexpr float HEAD_HUE = 0.33f;
constexpr float TAIL_HUE = 0.5f;
constexpr float FOOD_HUE = 0.0f;

Coordinate toCoordinate(Cell cell) {
    return {(uint8_t)(cell % WIDTH + 1), (uint8_t)(cell / WIDTH + 1)};
}
}

std::string SnakeGame::name() {
    return "Snake";
}

void SnakeGame::setup() {
    Display::clear();
    lastFrameMs = millis();
    reset();
}

void SnakeGame::reset() {
    body.clear();
    body = startBody(START_LENGTH, (uint8_t)(randomFraction() * CELL_COUNT) % CELL_COUNT);
    placeFood();
    stepSeconds = SLOW_STEP_SECONDS;
    gameOverSeconds = 0;
}

bool SnakeGame::placeFood() {
    Grid occupied{};
    for (Cell cell : body) occupied[cell] = 1;
    size_t freeCells = CELL_COUNT - body.size();
    if (freeCells == 0) return false;
    size_t pick = std::min(freeCells - 1, (size_t)(randomFraction() * freeCells));
    for (Cell cell = 0; cell < CELL_COUNT; cell++) {
        if (occupied[cell]) continue;
        if (pick-- == 0) {
            food = cell;
            break;
        }
    }
    return true;
}

void SnakeGame::step() {
    Cell next = chooseMove(body, food);
    if (next == NO_CELL) {
        gameOverSeconds = GAME_OVER_SECONDS;
        return;
    }
    bool eats = next == food;
    body.push_front(next);
    if (!eats) {
        body.pop_back();
    } else if (!placeFood()) {
        gameOverSeconds = GAME_OVER_SECONDS;
    }
}

void SnakeGame::render() {
    Image frame;
    bool finished = gameOverSeconds > 0;
    bool blinkOn = fmodf(gameOverSeconds, 0.4f) > 0.2f;
    size_t length = body.size();
    for (size_t i = length; i-- > 0;) {
        float t = length > 1 ? (float)i / (length - 1) : 0;
        HsbColor color = finished ? HsbColor(HEAD_HUE, 1.0f, blinkOn ? 0.6f : 0.1f)
                                 : HsbColor(HEAD_HUE + (TAIL_HUE - HEAD_HUE) * t, 1.0f, i == 0 ? 0.7f : 0.45f - 0.3f * t);
        frame.setColor(toCoordinate(body[i]), color);
    }
    if (!finished) {
        float pulse = 0.5f + 0.5f * sinf(millis() / 150.0f);
        frame.setColor(toCoordinate(food), HsbColor(FOOD_HUE, 1.0f, 0.3f + 0.4f * pulse));
    }
    Display::drawImage(frame);
    Display::show();
}

void SnakeGame::loop() {
    uint32_t now = millis();
    float elapsed = std::min(MAX_FRAME_SECONDS, (now - lastFrameMs) / 1000.0f);
    lastFrameMs = now;

    if (gameOverSeconds > 0) {
        gameOverSeconds -= elapsed;
        if (gameOverSeconds <= 0) reset();
    } else {
        stepSeconds -= elapsed;
        if (stepSeconds <= 0) {
            step();
            float progress = (float)body.size() / CELL_COUNT;
            stepSeconds += SLOW_STEP_SECONDS - (SLOW_STEP_SECONDS - FAST_STEP_SECONDS) * progress;
        }
    }
    render();
    delay(FRAME_MS);
}
