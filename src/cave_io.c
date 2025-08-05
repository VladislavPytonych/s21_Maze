
#include "cave_io.h"

Cave *load_cave(const char *filename) {
  FILE *file = fopen(filename, "r");
  if (!file)
    return NULL;

  Cave *cave = (Cave *)malloc(sizeof(Cave));
  if (!cave) {
    fclose(file);
    return NULL;
  }

  if (fscanf(file, "%d %d", &cave->rows, &cave->cols) != 2) {
    free(cave);
    fclose(file);
    return NULL;
  }

  for (int i = 0; i < cave->rows; i++) {
    for (int j = 0; j < cave->cols; j++) {
      if (fscanf(file, "%d", &cave->cells[i][j]) != 1) {
        free(cave);
        fclose(file);
        return NULL;
      }
    }
  }

  fclose(file);
  return cave;
}

void save_cave(Cave *cave, const char *filename) {
  FILE *file = fopen(filename, "w");
  if (!file)
    return;

  fprintf(file, "%d %d\n", cave->rows, cave->cols);

  for (int i = 0; i < cave->rows; i++) {
    for (int j = 0; j < cave->cols; j++) {
      fprintf(file, "%d ", cave->cells[i][j]);
    }
    fprintf(file, "\n");
  }

  fclose(file);
}
