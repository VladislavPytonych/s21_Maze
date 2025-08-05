#ifndef MAZE_IO_H
#define MAZE_IO_H

#include "maze_generator.h"

Maze *load_maze(const char *filename);
void save_maze(Maze *maze, const char *filename);

#endif
