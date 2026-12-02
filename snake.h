/*
 * Author: Trey  & Manolo 
 * Functionality: Shared constants, color pairs, structs, and function prototypes.
 */

#ifndef SNAKE_H
#define SNAKE_H

/* Each pit cell is 2 screen columns wide so color boxes look square */
#define CELL_WIDTH     2

/* Safe upper limits for dynamic terminal pit sizing */
#define MAX_PIT_WIDTH  40
#define MAX_PIT_HEIGHT 30
#define MAX_LENGTH     (MAX_PIT_WIDTH * MAX_PIT_HEIGHT)

#define START_LENGTH   3
#define START_SPEED    150
#define MIN_SPEED      75
// Banana boost: move at BOOST_SPEED for BOOST_TICKS moves
#define BOOST_SPEED    75
#define BOOST_TICKS    40
#define NUM_OBSTACLES  6

/* Directions */
#define UP    0
#define DOWN  1
#define LEFT  2
#define RIGHT 3

/* Fruit types */
#define FOOD_APPLE     0
#define FOOD_BANANA    1
#define FOOD_BLUEBERRY 2

/* ncurses color pair IDs */
#define PAIR_HEAD      1
#define PAIR_BODY      2
#define PAIR_APPLE     3
#define PAIR_BANANA    4
#define PAIR_BLUEBERRY 5
#define PAIR_OBSTACLE  6

/* One (row, col) position in the pit */
struct Point {
    int row;
    int col;
};

/* Holds all data for the game */
struct Game {
    struct Point snake[MAX_LENGTH];
    struct Point obstacles[NUM_OBSTACLES];
    struct Point food;
    int food_type;
    int pit_width;
    int pit_height;
    int win_length;
    int length;
    int direction;
    int turned;
    int running;
    int won;
    int speed;
    int boost_ticks;
    int score;
};

/* Game logic functions (snake_logic.c) */
void init_game(struct Game *game, int max_rows, int max_cols);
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

/* UI functions (snake_ui.c) */
int screen_row(int row);
int screen_col(int col);
void draw_border(struct Game *game);
void draw_obstacles(struct Game *game);
void draw_snake(struct Game *game);
void draw_food(struct Game *game);
void draw_game(struct Game *game);
void show_start_screen(struct Game *game);
void show_game_over(struct Game *game);
void end_game(struct Game *game);
#endif