#include "raylib.h"
#include "raymath.h"
#include <algorithm>
#include <iterator>
#include <numeric>
#include <vector>

struct Brick {
	//TODO:
	//Rectangle (fór position, widht, height)
	//Color
	//health
	// is_dead() / is_alive(),  get_rect()
};

struct Ball {
	//position, velocity, color, radius
	//update(), render(), get_rect()
};

struct Paddle {
  // rectangle, color, velocity
  // get_rect(), update(), render()
};

class Game {
public: 
  Game() {
	  //TODO: create window!
  }
  ~Game() {
	  //close window / "return the resource" 
  }
  void run() {
	  //TODO: implement game loop
  }
};

int main() {
  Game game;
  game.run();
  return 0;
}
