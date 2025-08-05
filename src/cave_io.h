
#ifndef CAVE_IO_H
#define CAVE_IO_H

#include "cave_generator.h"

Cave *load_cave(const char *filename);
void save_cave(Cave *cave, const char *filename);

#endif
