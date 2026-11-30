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
 * Functionality: Initializes curses, starts the game state, and runs the main loop.
 */
int main(void) {
    struct Game game;

    signal(SIGINT, handle_sigint);
    // Seed rand() so the food lands somewhere different every game
    srand(time(NULL));
    initscr();
    cbreak();
    noecho();
    curs_set(0);
    keypad(stdscr, TRUE);
    // Title and controls screen (ui.c)
    show_start_screen();
    init_game(&game);
    timeout(game.speed);

    while (game.running && !stop_signal) {
        // Rows are about twice as tall as columns are wide, so wait longer when moving up or down to keep the speed looking the same
        if (game.direction == UP || game.direction == DOWN) {
            timeout(game.speed * 2);
        } else {
            timeout(game.speed);
        }
        int key = getch();
        handle_input(&game, key);
        move_snake(&game);qqq
        check_food(&game);
        check_wall_collision(&game);
        check_obstacle_collision(&game);
        check_self_collision(&game);
        check_win_condition(&game);
        
        // Redraw the border, obstacles, snake, food, and score (ui.c)
        draw_game(&game);
    }

    // Win or lose screen (ui.c), skipped if Ctrl-C was pressed
    if (!stop_signal) {
        show_game_over(&game);
    }

    // Turn off curses and print the final result
    end_game(&game);

    return 0;
}