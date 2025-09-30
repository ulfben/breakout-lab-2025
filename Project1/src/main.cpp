#include "raylib.h"
#include "raymath.h"
#include <string>

constexpr auto WINDOW_WIDTH = 720;
constexpr auto WINDOW_HEIGHT = 360;
constexpr auto PADDLE_SPEED = 400.0f;
constexpr auto PADDLE_WIDTH = 80.0f;
constexpr auto PADDLE_HEIGHT = 14.0f;

struct Brick{	
	// Rectangle (for position, width, height)
	// Color
	// health
	//	update(dt), render(), is_dead(), get_rect()
};

struct Ball{
	// position, radius, velocity, color
	// update(), render(), get_rect(), is_reset()
	// launch(), nudge(delta), bounce(Axis), reset()
};

struct Paddle{
	Rectangle rect{0.0f, 0.0f, PADDLE_WIDTH, PADDLE_HEIGHT};
	Color color{RAYWHITE};
	Vector2 vel{0.0f, 0.0f};
	//center_at_bottom(), get_center_x()

	void update(float dt){		
		if(IsKeyDown(KEY_LEFT)){
			rect.x -= PADDLE_SPEED * dt;
		}
		if(IsKeyDown(KEY_RIGHT)){
			rect.x += PADDLE_SPEED * dt;
		}
		//TODO: keep in bounds! consider std::clamp
	}

	void render() const{
		DrawRectangleRec(rect, color);
	}

	Rectangle get_rect() const{
		return rect;
	}
};

class Game{
	Paddle paddle;
	//ball
	//std::vector<Brick> bricks
	//score

	void update(float dt){ 
		paddle.update(dt); 
	}

	void render() const {
		BeginDrawing();
		ClearBackground(BLACK);
		paddle.render();
		EndDrawing();
	}

public:
	Game(std::string title, int width, int height, int fps = 60){
		InitWindow(width, height, title.c_str());
		SetTargetFPS(fps);
	}

	~Game(){ 
		CloseWindow(); 
	}

	void run(){
		while(!WindowShouldClose()){
			auto dt = GetFrameTime();
			update(dt);
			render();
		}
	}
};

int main(){
	Game game("Breakout", WINDOW_WIDTH, WINDOW_HEIGHT);
	game.run();
	return 0;
}