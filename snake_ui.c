/*
 * Author: Manolo & Trey
 * Functionality: Draws the game with curses (dynamic pit border, color-box
 * snake, fruit types, obstacles, status bar, and BOOST! label), shows the start 
 * and game over screens, and cleans up at the end.
 */

#include <stdio.h>
#include <curses.h>
#include "snake.h"

// Screen row and column where the top-left corner of the border is drawn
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

    sprintf(status_line, "Score: %d | Length: %d/%d",
            game->score, game->length, game->win_length);
    mvaddstr(screen_row(game->pit_height), BOARD_LEFT, status_line);

    // Show BOOST! next to the status line while a banana boost is active
    if (game->boost_ticks > 0) {
        addstr("  BOOST!");
    }
    mvaddstr(screen_row(game->pit_height) + 1, BOARD_LEFT,
             "Fruits: [Red] Apple (+1) | [Yellow] Banana (Speed boost) | [Blue] Blueberry (+2)");

    refresh();
}

/*
 * Author: Manolo
 * Functionality: Shows the title, rules, fruit colors, and controls inside the
 * pit border and waits for a key before the game starts
 */
void show_start_screen(struct Game *game) {
    int row = screen_row(game->pit_height / 2 - 6);
    int col = screen_col(game->pit_width / 2) - 18;

    clear();
    draw_border(game);
    mvaddstr(row, col, "S  N  A  K  E");
    mvaddstr(row + 2, col, "Eat fruit to grow longer.");
    mvprintw(row + 3, col, "Reach a length of %d to win.", game->win_length);
    mvaddstr(row + 4, col, "Don't hit a wall, an obstacle (XX),");
    mvaddstr(row + 5, col, "or yourself!");
    mvaddstr(row + 7, col, "Red = Apple (+1)");
    mvaddstr(row + 8, col, "Yellow = Banana (speed boost)");
    mvaddstr(row + 9, col, "Blue = Blueberry (+2)");
    mvaddstr(row + 11, col, "Move:  arrow keys or W A S D");
    mvaddstr(row + 12, col, "Quit:  q");
    mvaddstr(row + 14, col, "Press any key to start...");
    refresh();

    // Wait as long as it takes for a key
    timeout(-1);
    getch();
}


/*
 * Author: Manolo
 * Functionality: Leaves the final board on screen and draws a box in the middle
 * that says if the player won or lost, with the final score. Waits for 'q' to end
 */
void show_game_over(struct Game *game) {
    int row = screen_row(game->pit_height / 2 - 3);
    int col = screen_col(game->pit_width / 2) - 12;
    int key = 0;

    // The game is over, so stop showing BOOST!
    game->boost_ticks = 0;

    draw_game(game);

    mvaddstr(row,     col, "+-----------------------+");
    mvaddstr(row + 1, col, "|                       |");
    if (game->won) {
        mvaddstr(row + 2, col, "|       YOU  WIN!       |");
    } else {
        mvaddstr(row + 2, col, "|       GAME OVER       |");
    }
    mvprintw(row + 3, col, "|    Final score: %-3d   |", game->score);
    mvaddstr(row + 4, col, "|                       |");
    mvaddstr(row + 5, col, "|    Press q to exit    |");
    mvaddstr(row + 6, col, "+-----------------------+");
    refresh();

    timeout(-1);
    while (key != 'q' && key != 'Q') {
        key = getch();
    }
}

/*
 * Author: Manolo
 * Functionality: Turns curses off so the terminal goes back to normal, then
 * prints the final result in the regular terminal
 */
void end_game(struct Game *game) {
    endwin();

    if (game->won) {
        printf("You Won! Final Score: %d | Final Length: %d\n", game->score, game->length);
    } else {
        printf("Game Over! Final Score: %d | Final Length: %d\n", game->score, game->length);
    }
    printf("Thanks for playing Snake!\n");
}