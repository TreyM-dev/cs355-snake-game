/*
 * Author: Manolo Bermeo
 * Functionality: Draws the game with curses (pit border, snake, and food)
 */
#include <stdlib.h>
#include <curses.h>
#include "snake.h"

// Screen row and column where the top-left corner of the border is drawn 
#define BOARD_TOP   2
#define BOARD_LEFT  2

// Each pit cell is 2 screen columns wide so the pit looks square 
#define CELL_WIDTH  1

/*
 * Author: Manolo Bermeo
 * Functionality: Converts a pit row into the screen row where it is drawn
 */
int screen_row(int row) {
    return BOARD_TOP + row;
}

/*
 * Author: Manolo Bermeo
 * Functionality: Converts a pit column into the screen column where it is drawn
 */
int screen_col(int col) {
    return BOARD_LEFT + col * CELL_WIDTH;
}

/*
 * Author: Manolo Bermeo
 * Functionality: Draws the visible border around the pit using "-" for the top and bottom 
 * "|" for the sides and "+" for the corners.
 */
void draw_border(void) {
    int top = screen_row(0);
    int bottom = screen_row(PIT_HEIGHT - 1);
    int left = screen_col(0);
    int right = screen_col(PIT_WIDTH - 1);

    // Top and bottom walls
    for (int col = left; col <= right; col++) {
        mvaddch(top, col, '-');
        mvaddch(bottom, col, '-');
    }

    // Left and right walls
    for (int row = top; row <= bottom; row++) {
        mvaddch(row, left, '|');
        mvaddch(row, right, '|');
    }

    // Corners
    mvaddch(top, left, '+');
    mvaddch(top, right, '+');
    mvaddch(bottom, left, '+');
    mvaddch(bottom, right, '+');
}

/*
 * Author: Manolo Bermeo
 * Functionality: Draws the snake with '@' for the head and 'o' for the body
 */
void draw_snake(struct Game *game) {
    // Draw the body first so the head always shows on top
    for (int i = game->length - 1; i > 0; i--) {
        mvaddch(screen_row(game->snake[i].row), screen_col(game->snake[i].col), 'o');
    }
    mvaddch(screen_row(game->snake[0].row), screen_col(game->snake[0].col), '@');
}

/*
 * Author: Manolo Bermeo
 * Functionality: Draws the food item as "*"
 */
void draw_food(struct Game *game) {
    mvaddch(screen_row(game->food.row), screen_col(game->food.col), '*');
}

/*
 * Author: Manolo Bermeo
 * Functionality: Draws each obstacle block inside the pit as 'X'
 */
void draw_obstacles(struct Game *game) {
    for (int i = 0; i < NUM_OBSTACLES; i++) {
        mvaddch(screen_row(game->obstacles[i].row), screen_col(game->obstacles[i].col), 'X');
    }
}

/*
 * Author: Manolo Bermeo
 * Functionality: Redraws the whole game screen for one tick and pushes to the terminal
 */
void draw_game(struct Game *game) {
    clear();
    mvaddstr(0, BOARD_LEFT, "SNAKE  -  Arrows/WASD to move, q to quit");
    draw_border();
    draw_obstacles(game);
    draw_food(game);
    draw_snake(game);
    refresh();
}

/*
 * Author: Manolo Bermeo
 * Functionality: Picks random spots inside the border until it finds one
 * the snake is not on, and puts the food there
 */
void place_food(struct Game *game) {
    int open_spot = 0;

    while (!open_spot) {
        // Rows and columns 1 to 20 are inside the border
        game->food.row = 1 + rand() % (PIT_HEIGHT - 2);
        game->food.col = 1 + rand() % (PIT_WIDTH - 2);

        // Try again if any snake segment is already on this spot
        open_spot = 1;
        for (int i = 0; i < game->length; i++) {
            if (game->snake[i].row == game->food.row && game->snake[i].col == game->food.col) {
                open_spot = 0;
            }
        }
    }
}