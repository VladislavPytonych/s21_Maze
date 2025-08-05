#ifndef SOLVER_H
#define SOLVER_H

#include <stdio.h>
#include <stdlib.h>

#include "maze_io.h"

int is_valid(int row, int col, int **visited, Maze *maze);
int check_wall(int row, int col, int row_dir, int col_dir, Maze *maze,
               Point start);
int solve(Maze *maze, int **visited, Point start, Point end, Point *path,
          int *pathLength);
void find_path(const char *filename, int start_x, int start_y, int end_x,
               int end_y);

#endif