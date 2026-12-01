/*
 * Author: Manolo & Trey
 * Functionality: Draws the game with curses (dynamic pit border, color-box
 *                snake, fruit types, obstacles, and status bar).
 */

#include <stdio.h>
#include <curses.h>
#include "snake.h"

/* Screen row and column where the top-left corner of the border is drawn */
#define BOARD_TOP   2
#define BOARD_LEFT  2

/*
 * Author: Manolo 
 * Functionality: Converts a pit row into the screen row where it is drawn.
 */
int screen_row(int row) {
    return BOARD_TOP + row;
}

/*
 * Author: Manolo 
 * Functionality: Converts a pit column into the screen column where it is drawn.
 */
int screen_col(int col) {
    return BOARD_LEFT + col * CELL_WIDTH;
}

/*
 * Author: Manolo 
 * Functionality: Draws the visible border around the pit using '-' for top/bottom,
 *                '|' for sides, and '+' for corners.
 */
void draw_border(struct Game *game) {
    int top = screen_row(0);
    int bottom = screen_row(game->pit_height - 1);
    int left = screen_col(0) + 1;
    int right = screen_col(game->pit_width - 1);

    /* Top and bottom walls */
    for (int col = left; col <= right; col++) {
        mvaddch(top, col, '-');
        mvaddch(bottom, col, '-');
    }

    /* Left and right walls */
    for (int row = top; row <= bottom; row++) {
        mvaddch(row, left, '|');
        mvaddch(row, right, '|');
    }

    /* Corners */
    mvaddch(top, left, '+');
    mvaddch(top, right, '+');
    mvaddch(bottom, left, '+');
    mvaddch(bottom, right, '+');
}

/*
 * Author: Trey 
 * Functionality: Draws interior pit obstacles as highlighted 'XX' blocks.
 */
void draw_obstacles(struct Game *game) {
    attron(COLOR_PAIR(PAIR_OBSTACLE));
    for (int i = 0; i < NUM_OBSTACLES; i++) {
        mvaddstr(screen_row(game->obstacles[i].row),
                 screen_col(game->obstacles[i].col), "XX");
    }
    attroff(COLOR_PAIR(PAIR_OBSTACLE));
}

/*
 * Author: Manolo & Trey 
 * Functionality: Draws the snake using solid color boxes (cyan head, green body).
 */
void draw_snake(struct Game *game) {
    /* Draw the body first so the head always shows on top */
    attron(COLOR_PAIR(PAIR_BODY));
    for (int i = game->length - 1; i > 0; i--) {
        mvaddstr(screen_row(game->snake[i].row),
                 screen_col(game->snake[i].col), "  ");
    }
    attroff(COLOR_PAIR(PAIR_BODY));

    attron(COLOR_PAIR(PAIR_HEAD));
    mvaddstr(screen_row(game->snake[0].row),
             screen_col(game->snake[0].col), "  ");
    attroff(COLOR_PAIR(PAIR_HEAD));
}

/*
 * Author: Manolo  & Trey 
 * Functionality: Draws the current fruit as a color-coded box
 *                (Red = Apple, Yellow = Banana, Blue = Blueberry).
 */
void draw_food(struct Game *game) {
    int pair = PAIR_APPLE;

    if (game->food_type == FOOD_BANANA) {
        pair = PAIR_BANANA;
    } else if (game->food_type == FOOD_BLUEBERRY) {
        pair = PAIR_BLUEBERRY;
    }

    attron(COLOR_PAIR(pair));
    mvaddstr(screen_row(game->food.row),
             screen_col(game->food.col), "  ");
    attroff(COLOR_PAIR(pair));
}

/*
 * Author: Manolo  & Trey 
 * Functionality: Redraws the full game screen, score, and fruit legend for one tick.
 */
void draw_game(struct Game *game) {
    char status_line[100];

    clear();
    mvaddstr(0, BOARD_LEFT, "SNAKE - Arrows/WASD to move | q to quit");

    draw_border(game);
    draw_obstacles(game);
    draw_food(game);
    draw_snake(game);

    sprintf(status_line, "Score: %d | Length: %d/%d | Speed: %dms",
            game->score, game->length, game->win_length, game->speed);
    mvaddstr(screen_row(game->pit_height), BOARD_LEFT, status_line);

    mvaddstr(screen_row(game->pit_height) + 1, BOARD_LEFT,
             "Fruits: [Red] Apple (+1) | [Yellow] Banana (Speed+) | [Blue] Blueberry (+2)");

    refresh();
}