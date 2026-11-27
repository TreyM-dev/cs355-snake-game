/*
 * Author: Trey Moses (Partner 1)
 * Functionality: Main program that sets up curses, handles Ctrl-C, and runs the game loop.
 */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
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
 * Functionality: Initializes curses, starts the game state, and runs the main loop.
 */
int main(void) {
    struct Game game;
    char status_line[80];

    signal(SIGINT, handle_sigint);
    srand(time(NULL));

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
        check_food(&game);
        check_wall_collision(&game);
        check_self_collision(&game);
        check_win_condition(&game);

        clear();

        sprintf(status_line, "Score: %d | Length: %d/%d | Press 'q' to quit",
                game.score, game.length, WIN_LENGTH);
        mvaddstr(0, 0, status_line);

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

    if (game.won) {
        printf("You Won! Final Score: %d | Final Length: %d\n", game.score, game.length);
    } else {
        printf("Game Over! Final Score: %d | Final Length: %d\n", game.score, game.length);
    }

    return 0;
}