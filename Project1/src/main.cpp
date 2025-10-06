#include "raylib.h"
#include "raymath.h"
#include <string>
#include <algorithm>

constexpr auto WINDOW_WIDTH = 720;
constexpr auto WINDOW_HEIGHT = 360;
constexpr auto PADDLE_SPEED = 400.0f;
constexpr auto PADDLE_WIDTH = 80.0f;
constexpr auto PADDLE_HEIGHT = 14.0f;
constexpr auto BALL_START_VELOCITY = Vector2{180.0f, -220.0f};

struct Brick{
	// Rectangle (for position, width, height)
	// Color
	// health
	//	update(dt), render(), is_dead(), get_rect()
};

enum class Axis{ X, Y };

struct Ball{		
	// nudge(delta), bounce(Axis)
	Vector2 pos{0, 0};
	Vector2 vel{0, 0};
	float radius{8.0f};
	Color color{RAYWHITE};

	Ball(){ reset(); }	

	void update(float dt){
		pos.x += vel.x * dt;
		pos.y += vel.y * dt;

		//keep Ball in the window
		if(pos.x < radius){ //left edge
			pos.x = radius;
			bounce(Axis::X);
		}
		if(pos.x > WINDOW_WIDTH-radius){ //right edge
			pos.x = WINDOW_WIDTH - radius;
			bounce(Axis::X);
		}
		if(pos.y < radius){ //top edge
			pos.y = radius; 
			bounce(Axis::Y);
		}
		if(pos.y - radius > WINDOW_HEIGHT){ //bottom edge - you loose! :(
			reset();
		}		
	}

	void render() const{
		DrawCircleV(pos, radius, RAYWHITE);
	}

	void reset(){
		pos = {WINDOW_WIDTH * 0.5f, WINDOW_HEIGHT * 0.5f};
		vel = {0, 0};
	}

	void launch(){
		reset();
		vel = BALL_START_VELOCITY;
	}

	bool is_still() const{
		return Vector2Length(vel) < 0.01f;
	}

	Rectangle get_rect() const{
		return Rectangle{
			pos.x - radius, //x
			pos.y - radius, //y
			radius * 2, //width
			radius * 2 //height
		};
	}

	void bounce(Axis axis){
		if(axis == Axis::X){
			vel.x *= -1.0f;
		} else{
			vel.y *= -1.0f;
		}
	}

	void nudge(Axis axis, float delta){
		if(axis == Axis::Y){
			pos.y += delta;
		} else{
			pos.x += delta;
		}
	}
};

struct Paddle{
	Rectangle rect{0.0f, 0.0f, PADDLE_WIDTH, PADDLE_HEIGHT};
	Color color{RAYWHITE};	

	Paddle(){
		reset_position();		
	}

	void update(float dt){
		if(IsKeyDown(KEY_LEFT)){
			rect.x -= PADDLE_SPEED * dt;
		}
		if(IsKeyDown(KEY_RIGHT)){
			rect.x += PADDLE_SPEED * dt;
		}
		rect.x = std::clamp(rect.x, 0.0f, WINDOW_WIDTH - rect.width);	
	}

	void render() const{
		DrawRectangleRec(rect, color);
	}

	Rectangle get_rect() const{
		return rect;
	}

	void reset_position(float margin = 24.0f){
		rect.x = (WINDOW_WIDTH * 0.5f) - (rect.width * 0.5f);
		rect.y = WINDOW_HEIGHT - margin - rect.height;
	}
};

class Game{
	Paddle paddle;
	Ball ball;
	//std::vector<Brick> bricks
	//score

	void update(float dt){
		if(ball.is_still()){
			DrawText("Press SPACE to launch the ball", 20, WINDOW_HEIGHT-28, 19, GRAY);
			if(IsKeyPressed(KEY_SPACE)){
				ball.launch();
			}
		}
		paddle.update(dt);
		ball.update(dt);

		if(CheckCollisionRecs(paddle.get_rect(), ball.get_rect())){
			Rectangle overlap = GetCollisionRec(paddle.get_rect(), ball.get_rect());
			bool hitFromSide = overlap.width < overlap.height;
			if(hitFromSide){ // the overlap is smaller on X, so we should separate on the X axis			
				float nudge = (ball.vel.x > 0 ? -overlap.width : overlap.width); //determine which side to nudge the ball towards
				ball.bounce(Axis::X);
				ball.nudge(Axis::X, nudge); //nudge the ball out of the collision								
			} else{ //smaller overlap on Y axis, so let's separate on this instead
				float nudge = (ball.vel.y > 0 ? -overlap.height : overlap.height);
				ball.bounce(Axis::Y);
				ball.nudge(Axis::Y, nudge);
			}
		}
	}

	void render() const{
		BeginDrawing();
		ClearBackground(BLACK);
		paddle.render();
		ball.render();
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
