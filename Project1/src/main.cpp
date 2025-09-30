#include "raylib.h"
#include "raymath.h"
#include <algorithm>
#include <iterator>
#include <numeric>
#include <string>
#include <vector>

struct Brick {
  // TODO:
  // Rectangle (fór position, widht, height)
  // Color
  // health
  //  is_dead() / is_alive(),  get_rect()
};

struct Ball {
  // position, velocity, color, radius
  // update(), render(), get_rect()
};

struct Paddle {
  // rectangle, color, velocity
  // get_rect(), update(), render()
};

class Game {
public:
  Game(std::string title, int width, int height, int fps = 60) {
    InitWindow(width, height, title.c_str());
    SetTargetFPS(fps);
  }
  ~Game() { CloseWindow(); }
  void run() {
    while (WindowShouldClose() == false) {
      // TODO: update() and render()
      BeginDrawing();
      ClearBackground(BLACK);      
      EndDrawing();
    }
  }
};

int main() {
  Game game("Breakout", 720, 360);
  game.run();
  return 0;
}
