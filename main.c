/*
 * Author: Trey
 * Functionality: Sets up curses, color pairs, terminal dimensions, SIGINT
 *                handling, and runs the main game loop using snake_ui.c.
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
 * Functionality: Initializes curses and colors, reads terminal size, and runs the loop.
 */
int main(void) {
    struct Game game;
    int max_rows;
    int max_cols;

    signal(SIGINT, handle_sigint);
    srand(time(NULL));

    initscr();
    cbreak();
    noecho();
    curs_set(0);
    keypad(stdscr, TRUE);

    if (has_colors()) {
        start_color();
        use_default_colors();
        init_pair(PAIR_HEAD,      COLOR_BLACK,  COLOR_CYAN);
        init_pair(PAIR_BODY,      COLOR_GREEN,  COLOR_GREEN);
        init_pair(PAIR_APPLE,     COLOR_RED,    COLOR_RED);
        init_pair(PAIR_BANANA,    COLOR_YELLOW, COLOR_YELLOW);
        init_pair(PAIR_BLUEBERRY, COLOR_BLUE,   COLOR_BLUE);
        init_pair(PAIR_OBSTACLE,  COLOR_WHITE,  COLOR_MAGENTA);
    }

    getmaxyx(stdscr, max_rows, max_cols);
    init_game(&game, max_rows, max_cols);
    // Title, rules, and controls screen
    show_start_screen(&game);
    while (game.running && !stop_signal) {
        draw_game(&game);

        // Move faster while a banana boost is active, then go back to normal
        if (game.boost_ticks > 0) {
            timeout(BOOST_SPEED);
            game.boost_ticks--;
        } else {
            timeout(game.speed);
        }
        int key = getch();

        handle_input(&game, key);
        move_snake(&game);
        check_food(&game);
        check_wall_collision(&game);
        check_obstacle_collision(&game);
        check_self_collision(&game);
        check_win_condition(&game);
    }

    // Win or lose screen
    if (!stop_signal) {
        show_game_over(&game);
    }
    
    // Turn off curses and print the final result
    end_game(&game);
    
    return 0;
}