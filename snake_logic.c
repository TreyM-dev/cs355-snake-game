/*
 * Author: Trey Moses (Partner 1)
 * Functionality: Initializes the game state, handles keyboard input, moves the
 *                snake, spawns food safely, and checks collisions and win conditions.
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
    game->turned = 0;

    /* Put head at index 0 and body segments to the left */
    for (int i = 0; i < START_LENGTH; i++) {
        game->snake[i].row = mid_row;
        game->snake[i].col = mid_col - i;
    }

    game->running = 1;
    game->won = 0;
    game->speed = START_SPEED;
    game->score = 0;

    spawn_food(game);
}

/*
 * Author: Trey Moses (Partner 1)
 * Functionality: Reads arrow keys or WASD to change the snake's direction
 *                (max one turn per tick, no 180-degree reversals) and handles 'q' to quit.
 */
void handle_input(struct Game *game, int key) {
    if (key == 'q' || key == 'Q') {
        game->running = 0;
        return;
    }

    if (game->turned) {
        return;
    }

    if ((key == KEY_UP || key == 'w' || key == 'W') && game->direction != DOWN) {
        game->direction = UP;
        game->turned = 1;
    } else if ((key == KEY_DOWN || key == 's' || key == 'S') && game->direction != UP) {
        game->direction = DOWN;
        game->turned = 1;
    } else if ((key == KEY_LEFT || key == 'a' || key == 'A') && game->direction != RIGHT) {
        game->direction = LEFT;
        game->turned = 1;
    } else if ((key == KEY_RIGHT || key == 'd' || key == 'D') && game->direction != LEFT) {
        game->direction = RIGHT;
        game->turned = 1;
    }
}

/*
 * Author: Trey Moses (Partner 1)
 * Functionality: Shifts each body segment to the position of the segment in
 *                front of it, moves the head one space, and unlocks turning for the next tick.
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

    game->turned = 0;
}

/*
 * Author: Trey Moses (Partner 1)
 * Functionality: Returns 1 if the given (row, col) overlaps any segment of the snake.
 */
int is_on_snake(struct Game *game, int row, int col) {
    for (int i = 0; i < game->length; i++) {
        if (game->snake[i].row == row && game->snake[i].col == col) {
            return 1;
        }
    }
    return 0;
}

/*
 * Author: Trey Moses (Partner 1)
 * Functionality: Places food at a random open spot inside the 20x20 playable pit.
 */
void spawn_food(struct Game *game) {
    int new_row;
    int new_col;

    do {
        new_row = (rand() % (PIT_HEIGHT - 2)) + 1;
        new_col = (rand() % (PIT_WIDTH - 2)) + 1;
    } while (is_on_snake(game, new_row, new_col));

    game->food.row = new_row;
    game->food.col = new_col;
}

/*
 * Author: Trey Moses (Partner 1)
 * Functionality: Checks if the snake's head reached the food; if so, grows the
 *                snake by 1, increases the score, and spawns new food.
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
        spawn_food(game);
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

/*
 * Author: Trey Moses (Partner 1)
 * Functionality: Ends the game if the snake's head runs into its own body.
 */
void check_self_collision(struct Game *game) {
    int head_row = game->snake[0].row;
    int head_col = game->snake[0].col;

    for (int i = 1; i < game->length; i++) {
        if (game->snake[i].row == head_row &&
            game->snake[i].col == head_col) {
            game->running = 0;
            break;
        }
    }
}

/*
 * Author: Trey Moses (Partner 1)
 * Functionality: Marks the game as won and stops the loop once the snake
 *                reaches half the perimeter of the border (WIN_LENGTH).
 */
void check_win_condition(struct Game *game) {
    if (game->length >= WIN_LENGTH) {
        game->won = 1;
        game->running = 0;
    }
}