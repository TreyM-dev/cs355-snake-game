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
 * Functionality: Initializes curses, starts the game state, and runs the Day 1 loop.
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

    init_game(&game);
    place_food(&game);
    timeout(game.speed);

   while (game.running && !stop_signal) {
        int key = getch();
        handle_input(&game, key);
        move_snake(&game);
        // Redraw screen
        draw_game(&game);
    }
      
    endwin();
    printf("Game exited.\n");
    return 0;
}