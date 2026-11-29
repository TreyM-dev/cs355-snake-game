# Author: Trey Moses (Partner 1)
# Functionality: Compiles and cleans the CS 355 curses Snake game.

CC = gcc
CFLAGS = -Wall -Wextra
LDFLAGS = -lncurses
TARGET = snake_game
SRCS = main.c snake_logic.c

all: $(TARGET)

$(TARGET): $(SRCS) snake.h
	$(CC) $(CFLAGS) $(SRCS) $(LDFLAGS) -o $(TARGET)

clean:
	rm -f $(TARGET) *.o