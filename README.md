# CS 355 Snake Game

A terminal-based Snake game written in C using the `curses` library for GitHub Codespaces.

## Team Roles & Responsibilities
- **Trey (Partner 1):** Project setup, shared data structures (`snake.h`), main `curses` game loop, `SIGINT` (`Ctrl-C`) signal handling, dynamic terminal pit sizing, input handling, snake movement, fruit effect mechanics, obstacle/wall/self collision detection, win/loss conditions, and `Makefile`.
- **Manolo (Partner 2):** `curses` UI renderer (`snake_ui.c`), square cell coordinate mapping, pit border design, color-box styling ideas, fruit effects concepts, and testing/demo preparation.

## How to Build and Run
In a GitHub Codespaces terminal:

```bash
make
./snake_game