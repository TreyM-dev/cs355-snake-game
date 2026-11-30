/*
 * Author: Trey 
 * Functionality: Main program that sets up curses, handles Ctrl-C, draws the
 *                pit border, obstacles, and game objects, and runs the main game loop.
 */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <signal.h>
#include <curses.h>
#include "snake.h"

int stop_signal = 0;

/*
 * Author: Trey 
 * Functionality: Catches Ctrl-C (SIGINT) so the game exits cleanly.
 */
void handle_sigint(int signum) {
    (void)signum;
    stop_signal = 1;
}

/*
 * Author: Trey 
 * Functionality: Draws the visible border around the snake pit using mvaddch().
 */
void draw_border(void) {
    for (int col = 0; col < PIT_WIDTH; col++) {
        mvaddch(0, col, '#');
        mvaddch(PIT_HEIGHT - 1, col, '#');
    }

    for (int row = 0; row < PIT_HEIGHT; row++) {
        mvaddch(row, 0, '#');
        mvaddch(row, PIT_WIDTH - 1, '#');
    }
}

/*
 * Author: Trey 
 * Functionality: Initializes curses, starts the game state, and runs the main loop.
 */
int main(void) {
    struct Game game;
    char status_line[80];

    signal(SIGINT, handle_sigint);
    srand(time(NULL));

    // Seed rand() so the food lands somewhere different every game
    srand(time(NULL));
    initscr();
    cbreak();
    noecho();
    curs_set(0);
    keypad(stdscr, TRUE);

    init_game(&game);
    place_food(&game);
    timeout(game.speed);

    while (game.running && !stop_signal) {
        int key = getch();
        handle_input(&game, key);
        move_snake(&game);
        check_food(&game);
        check_wall_collision(&game);
        check_obstacle_collision(&game);
        check_self_collision(&game);
        check_win_condition(&game);

        clear();

        /* Draw the visible pit border */
        draw_border();

        /* Draw interior obstacles */
        for (int i = 0; i < NUM_OBSTACLES; i++) {
            mvaddch(game.obstacles[i].row, game.obstacles[i].col, 'X');
        }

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

        /* Show score and controls below the pit */
        sprintf(status_line, "Score: %d | Length: %d/%d | Arrows/WASD to move | 'q' to quit",
                game.score, game.length, WIN_LENGTH);
        mvaddstr(PIT_HEIGHT + 1, 0, status_line);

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