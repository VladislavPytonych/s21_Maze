#ifndef MAZE_GENERATOR_H
#define MAZE_GENERATOR_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_SIZE 50
#define RESET "\033[0m"
#define RED "\033[31m"
#define GREEN "\033[32m"
#define BLUE "\033[34m"

typedef struct {
  int rows;
  int cols;
  int **vertical_walls;
  int **horizontal_walls;
} Maze;

typedef struct {
  int x, y;
} Point;

void init_maze(Maze *maze);
void generate_maze_walls(Maze *maze);
void print_maze(Maze *maze, Point *path, int pathLength);
Maze *generate_maze(int rows, int cols);

#endif
