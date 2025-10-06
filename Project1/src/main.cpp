#include "raylib.h"
#include "raymath.h"
#include <vector>
#include <string>
#include <algorithm>

constexpr auto WINDOW_WIDTH = 720;
constexpr auto WINDOW_HEIGHT = 360;
constexpr auto PADDLE_SPEED = 400.0f;
constexpr auto PADDLE_WIDTH = 80.0f;
constexpr auto PADDLE_HEIGHT = 14.0f;
constexpr auto BALL_START_VELOCITY = Vector2{180.0f, -220.0f};
constexpr auto BRICK_START_HEALTH = 1;
constexpr auto BRICK_WIDTH = 53.0f;
constexpr auto BRICK_HEIGHT = 20.0f;

struct Brick{
	Rectangle rect{0.0f, 0.0f, BRICK_WIDTH, BRICK_HEIGHT};
	Color color{WHITE};
	int health{BRICK_START_HEALTH}; // simple durability if you want to extend later

	Brick(float x, float y, Color c){
		rect.x = x;
		rect.y = y;
		color = c;
	}

	bool alive() const{
		return health > 0;
	}

	void render() const{
		DrawRectangleRec(rect, color);
	}

	Rectangle get_rect() const{
		return rect;
	}
};

enum class Axis{ X, Y };

struct Ball{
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
		if(pos.x > WINDOW_WIDTH - radius){ //right edge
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
	std::vector<Brick> bricks;
	//score

	void build_wall(){
		const int columns = 12;
		const float marginX = 16.0f; //distance from the screen edge, to first columsn of bricks
		const float marginY = 60.0f; //distance from the screen top, to first line of bricks
		const float gap = 4.0f; //space between bricks

		bricks.clear(); // empty the vector first, just in case
		for(int c = 0; c < columns; ++c){ //TODO: add multiple rows too! 
			float x = marginX + (c * (BRICK_WIDTH + gap));
			float y = marginY;
			Color color = Color{160u, 140u, 255u, 255u}; //TODO: maybe vary color by colum or row? 
			bricks.push_back(Brick(x, y, color));
		}
	}

	void check_collisions_with_bricks(){
		//find first brick that collides with the ball (if any!)
		auto it = std::find_if(bricks.begin(), bricks.end(), [&](const Brick& b){
			return b.alive() && CheckCollisionRecs(ball.get_rect(), b.get_rect());
							   });
		if(it == bricks.end()){
			return; //early return, since we have no collision and nothing else to do here.
		}
		
		it->health -= 1; //note the arrow operator, since 'it' is an iterator (like a pointer).
		Rectangle overlap = GetCollisionRec(ball.get_rect(), it->get_rect());		
		bool hitFromSide = overlap.width < overlap.height;
		if(hitFromSide){
			float nudge = (ball.vel.x > 0 ? overlap.width : -overlap.width);
			ball.nudge(Axis::X, nudge);
			ball.bounce(Axis::X);
		} else{
			float nudge = (ball.vel.y > 0 ? overlap.height : -overlap.height);
			ball.nudge(Axis::Y, nudge);
			ball.bounce(Axis::Y);
		}
	}

	void update(float dt){
		if(ball.is_still()){
			DrawText("Press SPACE to launch the ball", 20, WINDOW_HEIGHT - 28, 19, GRAY);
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

		check_collisions_with_bricks();
		std::erase_if(bricks, [](const Brick& b){ return !b.alive(); });
	}

	void render() const{
		BeginDrawing();
		ClearBackground(BLACK);
		paddle.render();
		ball.render();
		for(const auto& brick : bricks){		
			brick.render();			
		}
		EndDrawing();
	}

public:
	Game(std::string title, int width, int height, int fps = 60){
		InitWindow(width, height, title.c_str());
		SetTargetFPS(fps);
		build_wall();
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
