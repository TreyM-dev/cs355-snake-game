/*
 * Author: Trey Moses (Partner 1)
 * Functionality: Main program that sets up curses, handles Ctrl-C, and runs the game loop.
 */

#include <stdio.h>
#include <signal.h>
#include <curses.h>
#include "snake.h"

int stop_signal = 0;

/*
 * Author: Trey Moses (Partner 1)
 * Functionality: Catches Ctrl-C (SIGINT) so the game exits cleanly.
 */
void handle_sigint(int signum) {
    (void)signum;
    stop_signal = 1;
}

/*
 * Author: Trey Moses (Partner 1)
 * Functionality: Initializes curses, starts the game state, and runs the Day 1 loop.
 */
int main(void) {
    struct Game game;

    signal(SIGINT, handle_sigint);

    initscr();
    cbreak();
    noecho();
    curs_set(0);
    keypad(stdscr, TRUE);

    init_game(&game);
    timeout(game.speed);

   while (game.running && !stop_signal) {
        int key = getch();
        handle_input(&game, key);
        move_snake(&game);

        clear();
        mvaddstr(0, 0, "Snake Game - Day 2 Test (Arrows/WASD to move, 'q' to quit)");

        /* Draw the snake */
        for (int i = 0; i < game.length; i++) {
            if (i == 0) {
                mvaddch(game.snake[i].row, game.snake[i].col, 'O');
            } else {
                mvaddch(game.snake[i].row, game.snake[i].col, 'o');
            }
        }

        /* Draw the food */
        mvaddch(game.food.row, game.food.col, '$');

        refresh();
    }
      
    endwin();
    printf("Game exited.\n");
    return 0;
}