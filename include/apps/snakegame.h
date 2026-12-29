#pragma once

#include <string>
#include "app.h"
#include "apps/snakeai.h"

namespace qlocktoo {
// A computer-controlled snake chasing food; it restarts after filling the whole board.
class SnakeGame : public App {
   private:
    snakeai::Body body;
    snakeai::Cell food = 0;
    float stepSeconds = 0;
    float gameOverSeconds = 0;
    uint32_t lastFrameMs = 0;

    void reset();
    bool placeFood();
    void step();
    void render();

   protected:
    void setup() override;
    void loop() override;

   public:
    SnakeGame() : App() {}
    std::string name() override;
};
}
