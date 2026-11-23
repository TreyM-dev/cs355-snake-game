/*
 * Author: Trey Moses (Partner 1)
 * Functionality: Sets up the starting snake position and checks for quit input.
 */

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
 * Functionality: Stops the game loop if the player presses 'q' or 'Q'.
 */
void check_quit(struct Game *game, int key) {
    if (key == 'q' || key == 'Q') {
        game->running = 0;
    }
}