/*
 * Author: Trey Moses (Partner 1)
 * Functionality: Initializes the game state, handles keyboard input, moves the
 *                snake, handles food growth, and checks wall collisions.
 */

#include <stdlib.h>
#include <curses.h>
#include "snake.h"

/*
 * Author: Trey Moses (Partner 1)
 * Functionality: Places the 3-character snake in the center facing right
 *                and sets starting food, speed, and running state.
 */
void init_game(struct Game *game) {
    int mid_row = PIT_HEIGHT / 2;
    int mid_col = PIT_WIDTH / 2;

    game->length = START_LENGTH;
    game->direction = RIGHT;

    /* Put head at index 0 and body segments to the left */
    for (int i = 0; i < START_LENGTH; i++) {
        game->snake[i].row = mid_row;
        game->snake[i].col = mid_col - i;
    }

    /* Temporary food spot until Partner 2 adds random food */
    game->food.row = mid_row;
    game->food.col = mid_col + 5;

    game->running = 1;
    game->speed = START_SPEED;
    game->score = 0;
}

/*
 * Author: Trey Moses (Partner 1)
 * Functionality: Reads arrow keys or WASD to change the snake's direction
 *                while preventing instant 180-degree reversals, and handles 'q' to quit.
 */
void handle_input(struct Game *game, int key) {
    if (key == 'q' || key == 'Q') {
        game->running = 0;
    } else if ((key == KEY_UP || key == 'w' || key == 'W') && game->direction != DOWN) {
        game->direction = UP;
    } else if ((key == KEY_DOWN || key == 's' || key == 'S') && game->direction != UP) {
        game->direction = DOWN;
    } else if ((key == KEY_LEFT || key == 'a' || key == 'A') && game->direction != RIGHT) {
        game->direction = LEFT;
    } else if ((key == KEY_RIGHT || key == 'd' || key == 'D') && game->direction != LEFT) {
        game->direction = RIGHT;
    }
}

/*
 * Author: Trey Moses (Partner 1)
 * Functionality: Shifts each body segment to the position of the segment in
 *                front of it, then moves the head one space in the current direction.
 */
void move_snake(struct Game *game) {
    /* Shift body segments from tail toward the head */
    for (int i = game->length - 1; i > 0; i--) {
        game->snake[i] = game->snake[i - 1];
    }

    /* Move the head one space based on the current direction */
    if (game->direction == UP) {
        game->snake[0].row--;
    } else if (game->direction == DOWN) {
        game->snake[0].row++;
    } else if (game->direction == LEFT) {
        game->snake[0].col--;
    } else if (game->direction == RIGHT) {
        game->snake[0].col++;
    }
}

/*
 * Author: Trey Moses (Partner 1)
 * Functionality: Checks if the snake's head reached the food; if so, grows the
 *                snake by 1, increases the score, and places new food in the pit.
 */
void check_food(struct Game *game) {
    if (game->snake[0].row == game->food.row &&
        game->snake[0].col == game->food.col) {

        /* Grow the snake by 1 segment */
        if (game->length < MAX_LENGTH) {
            game->snake[game->length] = game->snake[game->length - 1];
            game->length++;
        }

        game->score++;

        /* Spawn new food randomly inside the 20x20 playable pit (rows/cols 1 to 20) */
        game->food.row = (rand() % (PIT_HEIGHT - 2)) + 1;
        game->food.col = (rand() % (PIT_WIDTH - 2)) + 1;
    }
}

/*
 * Author: Trey Moses (Partner 1)
 * Functionality: Ends the game if the snake's head hits the pit border walls
 *                (row/col 0 or PIT_HEIGHT - 1 / PIT_WIDTH - 1).
 */
void check_wall_collision(struct Game *game) {
    int head_row = game->snake[0].row;
    int head_col = game->snake[0].col;

    if (head_row <= 0 || head_row >= PIT_HEIGHT - 1 ||
        head_col <= 0 || head_col >= PIT_WIDTH - 1) {
        game->running = 0;
    }
}