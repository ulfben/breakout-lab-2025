#include "raylib.h"
#include "raymath.h"
#include <string>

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

		//keep pall in the window
		if(pos.x < radius){ //left
			pos.x = radius; //move the ball out of the wall, and then
			vel.x *= -1.0f; //"bounce" off the wall by reversing (aka: reflecting) x velocity
		}
		if(pos.x > WINDOW_WIDTH-radius){ //right
			pos.x = WINDOW_WIDTH - radius;
			vel.x *= -1.0f;
		}
		if(pos.y < radius){ //top
			pos.y = radius; 
			vel.y *= -1.0f; //"bounce" of the top wall by reflecting y velocity 
		}

		if(pos.y - radius > WINDOW_HEIGHT){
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

	Rectangle get_rect() const{ //remember that Paddle is a circle (position and radius), so we need to do a bit of math to get a Rectangle
		return {
			pos.x - radius, //x
			pos.y - radius, //y
			radius * 2, //width
			radius * 2 //height
		};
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

		if(rect.x < 0){ //keep paddle in window. TODO: replace this branch with std::clamp
			rect.x = 0;
		} else if(rect.x > WINDOW_WIDTH - rect.width){
			rect.x = WINDOW_WIDTH - rect.width;
		}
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

		if(CheckCollisionRecs(paddle.get_rect(), ball.get_rect())){ //rect-rect intersection test
			Rectangle hit = GetCollisionRec(paddle.get_rect(), ball.get_rect());
			if(hit.width < hit.height){ // smaller overlap on X, means we want to separate on the X axis
				ball.vel.x *= -1.0f; //bounce X
				ball.pos.x -= hit.width; //nudge the ball out of the collision				
			} else{ //smaller overlap on Y axis, so let's separate on this instead
				ball.vel.y *= -1.0f; //bounce Y
				ball.pos.y -= hit.height;				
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
