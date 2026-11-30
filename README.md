# CS 355 Snake Game

A terminal-based Snake game written in C using the `curses` library for GitHub Codespaces.

## Team Roles & Responsibilities
- **Trey:** Project setup, shared data structures (`snake.h`), main `curses` game loop, `SIGINT` (`Ctrl-C`) signal handling, keyboard input handling, snake movement and growth mechanics, safe food spawning, wall/self collision detection, win/loss conditions, and `Makefile`.
- **Manolo:** Curses user interface in `ui.c`: pit border, snake, food, and obstacle drawing, score and length display, start screen with rules and controls, game over / win screen, end-of-game cleanup, integrating the UI with the game loop, testing, and demonstration preparation.

## How to Build and Run
In a GitHub Codespaces terminal:

```bash
make
./snake_game
