#include "raylib.h"
#include "raymath.h"
#include <algorithm>
#include <iterator>
#include <numeric>
#include <print>
#include <string>
#include <vector>

constexpr auto PADDLE_SPEED = 400.0f;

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
  Vector2 pos{0.0f, 0.0f};
  float width = 80.0f;
  float height = 14.0f;
  Color color{RAYWHITE};
  Vector2 vel{0.0f, 0.0f};

  void update(float dt) {
	vel.x = 0.0f;
	if (IsKeyDown(KEY_LEFT)) {
	  vel.x = -PADDLE_SPEED;
	} else if (IsKeyDown(KEY_RIGHT)) {
	  vel.x = PADDLE_SPEED;
	}
	pos += vel * dt;
  }
  void render() const { DrawRectangleRec(get_rect(), color); }

  Rectangle get_rect() const { return {pos.x, pos.y, width, height}; }
};

class Game {
  Paddle paddle;
  void update(float dt) { paddle.update(dt); }
  void render() const {
	BeginDrawing();
	ClearBackground(BLACK);
	paddle.render();
	EndDrawing();
  }

public:
  Game(std::string title, int width, int height, int fps = 60) {
	InitWindow(width, height, title.c_str());
	SetTargetFPS(fps);
  }
  ~Game() { CloseWindow(); }
  void run() {
	while (WindowShouldClose() == false) {
	  auto dt = GetFrameTime();
	  update(dt);
	  render();
	}
  }
};

int main() {
  Game game("Breakout", 720, 360);
  game.run();
  return 0;
}
