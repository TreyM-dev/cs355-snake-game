# CS 355 Snake Game

A terminal-based Snake game written in C using the `curses` library for GitHub Codespaces.

## Team Roles & Responsibilities
- **Trey Moses (Partner 1):** Project setup, shared data structures (`snake.h`), main `curses` game loop, `SIGINT` (`Ctrl-C`) signal handling, keyboard input handling, snake movement and growth mechanics, safe food spawning, wall/self collision detection, win/loss conditions, visible pit border, and `Makefile`.
- **Manolo (Partner 2):** UI design, testing support, and demonstration preparation.

## How to Build and Run
In a GitHub Codespaces terminal:

```bash
make
./snake_game
