
#ifndef CAVE_GENERATOR_H
#define CAVE_GENERATOR_H

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 50

typedef struct {
  int rows;
  int cols;
  int cells[MAX_SIZE][MAX_SIZE];
} Cave;

void print_cave(Cave *cave);
void update_cave(Cave *cave, int birth_limit, int death_limit);
Cave *generate_cave(int rows, int cols, int chance);

#endif
