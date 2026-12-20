# Breakout Clone (C++ / Raylib)

An in-class exercise for **Introduction to C++ for Game Developers**  
Department of Game Design – Uppsala University

---

## 🎮 About the project
We are re-creating the 1976 arcade game [*Breakout*](https://youtu.be/tT70Tv6D41o?si=T8bdsnGY5QrrJ-8U) as a learning exercise.  
The goals are **pedagogical**, not to make the most polished or feature-rich game:

- Practice writing **User Defined Types** (enum, structs and classes)  
- Apply **standard algorithms** (`std::find_if`, `std::erase_if`, `std::count_if`, …)  
- Explore **basic game architecture** (game loop, update & render separation)  
- Gain hands-on experience with **[raylib](https://www.raylib.com/)** for graphics and input  

---

## 📚 Learning objectives
By the end of the exercise, students should be able to:

- Deconstruct a small existing game and plan for its implementation
- Define and use custom types (enum, struct and class) to represent game objects (Ball, Paddle, Brick, …)  
- Replace manual loops with expressive `std` algorithms
- Apply basic lambda functions in practice
- Structure a small game into logical parts (init, update, render, teardown)

## Step by step

The game is built in small steps, each tagged in the repository. Check out a tag to see the game at that point.

| Tag | Step |
| --- | --- |
| [00-starter](https://github.com/ulfben/breakout-lab-2025/tree/00-starter) | A window and a game loop that runs until the player quits. |
| [01-paddle](https://github.com/ulfben/breakout-lab-2025/tree/01-paddle) | A paddle that moves with the keyboard, stays inside the window and resets to the centre. |
| [02-ball](https://github.com/ulfben/breakout-lab-2025/tree/02-ball) | A ball that can be served, moves and resets. |
| [03-basic-collisions](https://github.com/ulfben/breakout-lab-2025/tree/03-basic-collisions) | Collisions between ball and paddle, and on-screen instructions for serving. |
| [04-refactor-for-clarity](https://github.com/ulfben/breakout-lab-2025/tree/04-refactor-for-clarity) | Refactor: remove duplication and clarify the collision logic. |
| [05-bricks](https://github.com/ulfben/breakout-lab-2025/tree/05-bricks) | A brick type and a wall built from bricks. |
| [06-ball-vs-brick](https://github.com/ulfben/breakout-lab-2025/tree/06-ball-vs-brick) | The ball destroys bricks, and destroyed bricks are removed. |
| [07-refactor-collisions](https://github.com/ulfben/breakout-lab-2025/tree/07-refactor-collisions) | Refactor: one way to handle all collisions, and a rendering fix. |
| [08-brick-grid](https://github.com/ulfben/breakout-lab-2025/tree/08-brick-grid) | Several rows of bricks, coloured by row. |
