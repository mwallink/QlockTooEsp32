// Host test: g++ -std=c++17 test/snake_ai_test.cpp && ./a.out
#include <cstdio>
#include <random>
#include "../include/apps/snakeai.h"

using namespace qlocktoo::snakeai;

static bool adjacent(Cell a, Cell b) {
    Cell next[4];
    for (uint8_t i = 0, n = neighbours(a, next); i < n; i++) {
        if (next[i] == b) return true;
    }
    return false;
}

static Cell randomFood(const Body &body, std::mt19937 &rng) {
    Grid occupied{};
    for (Cell cell : body) occupied[cell] = 1;
    size_t index = std::uniform_int_distribution<size_t>(0, CELL_COUNT - body.size() - 1)(rng);
    for (Cell cell = 0; cell < CELL_COUNT; cell++) {
        if (!occupied[cell] && index-- == 0) return cell;
    }
    return NO_CELL;
}

static bool cycleIsClosedPath() {
    for (Cell cell = 0; cell < CELL_COUNT; cell++) {
        Cell next[4];
        bool hasSuccessor = false;
        for (uint8_t i = 0, n = neighbours(cell, next); i < n; i++) hasSuccessor |= cycleDistance(cell, next[i]) == 1;
        if (!hasSuccessor) return false;
    }
    return true;
}

int main() {
    if (!cycleIsClosedPath()) {
        std::printf("cycle is not a closed path\n");
        return 1;
    }
    const int games = 500;
    long totalSteps = 0;
    for (int game = 0; game < games; game++) {
        std::mt19937 rng(game);
        Body body = startBody(3, game % CELL_COUNT);
        Cell food = randomFood(body, rng);
        for (int sinceFood = 0; body.size() < CELL_COUNT; sinceFood++) {
            if (sinceFood > (int)CELL_COUNT) {
                std::printf("game %d: no food eaten for a full cycle at length %zu\n", game, body.size());
                return 1;
            }
            Cell next = chooseMove(body, food);
            Grid blocked{};
            for (size_t i = 0; i + 1 < body.size(); i++) blocked[body[i]] = 1;
            if (next == NO_CELL || !adjacent(body.front(), next) || blocked[next]) {
                std::printf("game %d: illegal move at length %zu\n", game, body.size());
                return 1;
            }
            body.push_front(next);
            totalSteps++;
            if (next == food) {
                sinceFood = 0;
                if (body.size() < CELL_COUNT) food = randomFood(body, rng);
            } else {
                body.pop_back();
            }
        }
    }
    std::printf("%d/%d games filled the board, %ld steps per game on average\n", games, games, totalSteps / games);
    return 0;
}