/*
 * Author: Manolo Bermeo
 * Functionality: Draws the game with curses (score, pit border, obstacles, snake, and food), 
 * shows the start and game over screens, and cleans up when the game ends
 */
#include <stdio.h>
#include <curses.h>
#include "snake.h"

// Screen row and column where the top-left corner of the border is drawn 
#define BOARD_TOP   2
#define BOARD_LEFT  2

// Each pit cell is 1 screen column wide so the 42-wide pit fits the terminal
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
 * Functionality: Shows the score and how long the snake is compared to the
 * length needed to win
 */
void draw_score(struct Game *game) {
    mvprintw(1, BOARD_LEFT, "Score: %d    Length: %d / %d", game->score, game->length, WIN_LENGTH);
}

/*
 * Author: Manolo Bermeo
 * Functionality: Redraws the whole game screen for one tick and pushes to the terminal
 */
void draw_game(struct Game *game) {
    clear();
    mvaddstr(0, BOARD_LEFT, "SNAKE  -  Arrows/WASD to move, q to quit");
    draw_score(game);
    draw_border();
    draw_obstacles(game);
    draw_food(game);
    draw_snake(game);
    refresh();
}

/*
 * Author: Manolo Bermeo
 * Functionality: Shows the title, rules, and controls inside the border and
 * waits for the player to press a key before the game starts
 */
void show_start_screen(void) {
    int col = screen_col(3);

    clear();
    draw_border();
    mvaddstr(screen_row(3), col, "S  N  A  K  E");
    mvaddstr(screen_row(6), col, "Eat the * to grow one longer.");
    mvprintw(screen_row(7), col, "Reach a length of %d to win.", WIN_LENGTH);
    mvaddstr(screen_row(8), col, "Don't hit a wall, an X, or yourself!");
    mvaddstr(screen_row(11), col, "Move:  arrow keys or W A S D");
    mvaddstr(screen_row(12), col, "Quit:  q");
    mvaddstr(screen_row(16), col, "Press any key to start...");
    refresh();

    // Wait as long as it takes for a key, then the game loop sets its own speed
    timeout(-1);
    getch();
}

/*
 * Author: Manolo Bermeo
 * Functionality: Leaves the final board on screen and draws a box over the middle
 * that says if the player won or lost, with the final score. Waits for 'q' so a
 * leftover arrow key can't skip it
 */
void show_game_over(struct Game *game) {
    int row = screen_row(PIT_HEIGHT / 2 - 3);
    int col = screen_col(8);
    int key = 0;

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
 * Author: Manolo Bermeo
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