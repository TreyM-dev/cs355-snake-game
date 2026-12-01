# CS 355 Snake Game

A terminal-based Snake game written in C using the `curses` library for GitHub Codespaces.

## Team Roles & Responsibilities
- **Trey (Partner 1):** Project setup, shared data structures (`snake.h`), main `curses` game loop, `SIGINT` (`Ctrl-C`) signal handling, dynamic terminal pit sizing, input handling, snake movement, fruit effect mechanics, obstacle/wall/self collision detection, win/loss conditions, and `Makefile`.

- **Manolo (Partner 2):** `curses` UI renderer (`snake_ui.c`): square cell coordinate mapping (`screen_row`/`screen_col`), pit border, snake, fruit, and obstacle drawing, color-box styling, start screen with rules and controls, game over / win screen, end-of-game cleanup (`end_game`), integrating the UI with the game loop, the pit fix, and testing/demo preparation.

## How to Build and Run
In a GitHub Codespaces terminal:

```bash
make
./snake_game