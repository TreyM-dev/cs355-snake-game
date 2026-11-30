/*
 * Author: Trey Moses (Partner 1)
 * Functionality: Defines shared constants, structs, and function prototypes
 *                for the Snake game state, snake body, and game loop.
 */

 #ifndef SNAKE_H 
 #define SNAKE_H


 /* 20x20 playable pit + 1-character border on each side = 22x22 */
 #define PIT_WIDTH 22
 #define PIT_HEIGHT 22

 /* Win length = half the perimeter of the border */
#define WIN_LENGTH (PIT_WIDTH + PIT_HEIGHT)

#define START_LENGTH 3
#define MAX_LENGTH   (PIT_WIDTH * PIT_HEIGHT)
#define START_SPEED  150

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
    struct Point food;
    int length;
    int direction;
    int running;
    int speed;
    int score;
};


void init_game(struct Game *game);
void handle_input(struct Game *game, int key);
void move_snake(struct Game *game);

/*
 * Author: Manolo Bermeo
 * Functionality: Prototypes for the curses user interface in ui.c
 */
void draw_game(struct Game *game);
void place_food(struct Game *game);

#endif