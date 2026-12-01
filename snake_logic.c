/*
 * Author: Trey
 * Functionality: Initializes dynamic pit dimensions, snake state, obstacles,
 *                fruit effects, input handling, movement, and collision/win checks.
 */

#include <stdlib.h>
#include <curses.h>
#include "snake.h"

/*
 * Author: Trey 
 * Functionality: Sizes the pit based on terminal dimensions, places the snake
 *                in the center facing right, and positions scaled obstacles.
 */
void init_game(struct Game *game, int max_rows, int max_cols) {
    /* Fit pit inside current terminal window (leaving space for headers/legend) */
    game->pit_height = max_rows - 5;
    game->pit_width = (max_cols - 4) / CELL_WIDTH;

    if (game->pit_height < 12) game->pit_height = 12;
    if (game->pit_height > MAX_PIT_HEIGHT) game->pit_height = MAX_PIT_HEIGHT;

    if (game->pit_width < 12) game->pit_width = 12;
    if (game->pit_width > MAX_PIT_WIDTH) game->pit_width = MAX_PIT_WIDTH;

    /* Win length = half the perimeter of the border */
    game->win_length = game->pit_width + game->pit_height;

    int mid_row = game->pit_height / 2;
    int mid_col = game->pit_width / 2;

    game->length = START_LENGTH;
    game->direction = RIGHT;
    game->turned = 0;

    /* Put head at index 0 and body segments to the left */
    for (int i = 0; i < START_LENGTH; i++) {
        game->snake[i].row = mid_row;
        game->snake[i].col = mid_col - i;
    }

    /* Place two 3-block horizontal obstacles scaled to the pit size */
    int obs1_row = game->pit_height / 4;
    int obs1_col = game->pit_width / 4;
    game->obstacles[0].row = obs1_row; game->obstacles[0].col = obs1_col;
    game->obstacles[1].row = obs1_row; game->obstacles[1].col = obs1_col + 1;
    game->obstacles[2].row = obs1_row; game->obstacles[2].col = obs1_col + 2;

    int obs2_row = (game->pit_height * 3) / 4;
    int obs2_col = (game->pit_width * 3) / 4 - 2;
    game->obstacles[3].row = obs2_row; game->obstacles[3].col = obs2_col;
    game->obstacles[4].row = obs2_row; game->obstacles[4].col = obs2_col + 1;
    game->obstacles[5].row = obs2_row; game->obstacles[5].col = obs2_col + 2;

    game->running = 1;
    game->won = 0;
    game->speed = START_SPEED;
    game->score = 0;

    spawn_food(game);
}

/*
 * Author: Trey 
 * Functionality: Reads arrow keys or WASD to change direction (max one turn
 *                per tick, no 180-degree reversals) and handles 'q' to quit.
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
 * Author: Trey 
 * Functionality: Shifts body segments forward, moves the head one space,
 *                and unlocks turning for the next tick.
 */
void move_snake(struct Game *game) {
    for (int i = game->length - 1; i > 0; i--) {
        game->snake[i] = game->snake[i - 1];
    }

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
 * Author: Trey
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
 * Author: Trey Moses 
 * Functionality: Returns 1 if the given (row, col) overlaps any obstacle in the pit.
 */
int is_on_obstacle(struct Game *game, int row, int col) {
    for (int i = 0; i < NUM_OBSTACLES; i++) {
        if (game->obstacles[i].row == row && game->obstacles[i].col == col) {
            return 1;
        }
    }
    return 0;
}

/*
 * Author: Trey Moses 
 * Functionality: Spawns a random fruit (Apple, Banana, or Blueberry) at an open
 *                spot inside the playable pit, avoiding the snake and obstacles.
 */
void spawn_food(struct Game *game) {
    int new_row;
    int new_col;
    int roll;

    do {
        new_row = (rand() % (game->pit_height - 2)) + 1;
        new_col = (rand() % (game->pit_width - 2)) + 1;
    } while (is_on_snake(game, new_row, new_col) || is_on_obstacle(game, new_row, new_col));

    game->food.row = new_row;
    game->food.col = new_col;

    /* 50% Apple, 30% Banana (speed boost), 20% Blueberry (+2 growth) */
    roll = rand() % 10;
    if (roll < 5) {
        game->food_type = FOOD_APPLE;
    } else if (roll < 8) {
        game->food_type = FOOD_BANANA;
    } else {
        game->food_type = FOOD_BLUEBERRY;
    }
}

/*
 * Author: Trey 
 * Functionality: Applies fruit effects when eaten:
 *                Apple (+1 length, +1 score),
 *                Banana (+1 length, +2 score, faster speed),
 *                Blueberry (+2 length, +2 score).
 */
void check_food(struct Game *game) {
    if (game->snake[0].row == game->food.row &&
        game->snake[0].col == game->food.col) {

        int growth = 1;

        if (game->food_type == FOOD_BLUEBERRY) {
            growth = 2;
            game->score += 2;
        } else if (game->food_type == FOOD_BANANA) {
            game->score += 2;
            if (game->speed > MIN_SPEED) {
                game->speed -= 15;
            }
        } else {
            game->score += 1;
        }

        for (int i = 0; i < growth; i++) {
            if (game->length < MAX_LENGTH) {
                game->snake[game->length] = game->snake[game->length - 1];
                game->length++;
            }
        }

        spawn_food(game);
    }
}

/*
 * Author: Trey 
 * Functionality: Ends the game if the snake's head hits the pit border walls.
 */
void check_wall_collision(struct Game *game) {
    int head_row = game->snake[0].row;
    int head_col = game->snake[0].col;

    if (head_row <= 0 || head_row >= game->pit_height - 1 ||
        head_col <= 0 || head_col >= game->pit_width - 1) {
        game->running = 0;
    }
}

/*
 * Author: Trey 
 * Functionality: Ends the game if the snake's head hits any interior obstacle.
 */
void check_obstacle_collision(struct Game *game) {
    if (is_on_obstacle(game, game->snake[0].row, game->snake[0].col)) {
        game->running = 0;
    }
}

/*
 * Author: Trey 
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
 * Author: Trey 
 * Functionality: Marks the game as won once the snake reaches half the border perimeter.
 */
void check_win_condition(struct Game *game) {
    if (game->length >= game->win_length) {
        game->won = 1;
        game->running = 0;
    }
}