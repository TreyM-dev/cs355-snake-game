
/*
 * Author: Trey 
 * Functionality: Shared constants, structs, and function prototypes for the Snake game.
 */

#ifndef SNAKE_H
#define SNAKE_H

/* 40x20 playable pit + 1-character border on each side = 42x22 */
#define PIT_WIDTH  42
#define PIT_HEIGHT 22

/* Win length = half the perimeter of the border (64) */
#define WIN_LENGTH (PIT_WIDTH + PIT_HEIGHT)

#define START_LENGTH  3
#define MAX_LENGTH    (PIT_WIDTH * PIT_HEIGHT)
#define START_SPEED   150
#define NUM_OBSTACLES 6

/* Directions */
#define UP    0
#define DOWN  1
#define LEFT  2
#define RIGHT 3

/* One (row, col) position on the screen */
struct Point {
    int row;
    int col;
};

/* Holds all data for the game */
struct Game {
    struct Point snake[MAX_LENGTH];
    struct Point obstacles[NUM_OBSTACLES];
    struct Point food;
    int length;
    int direction;
    int turned;
    int running;
    int won;
    int speed;
    int score;
};

/* functions (snake_logic.c) */
void init_game(struct Game *game);
void handle_input(struct Game *game, int key);
void move_snake(struct Game *game);
int is_on_snake(struct Game *game, int row, int col);
int is_on_obstacle(struct Game *game, int row, int col);
void spawn_food(struct Game *game);
void check_food(struct Game *game);
void check_wall_collision(struct Game *game);
void check_obstacle_collision(struct Game *game);
void check_self_collision(struct Game *game);
void check_win_condition(struct Game *game);

/*
 * Author: Manolo Bermeo
 * Functionality: Prototypes for the curses user interface in ui.c
 */
void draw_game(struct Game *game);
void show_start_screen(void);
void show_game_over(struct Game *game);
void end_game(struct Game *game);
#endif