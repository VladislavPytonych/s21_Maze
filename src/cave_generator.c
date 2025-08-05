
#include "cave_generator.h"

void print_cave(Cave *cave) {
  for (int i = 0; i < cave->rows; i++) {
    for (int j = 0; j < cave->cols; j++) {
      printf("%c ", cave->cells[i][j] ? '#' : ' ');
    }
    printf("\n");
  }
}

void update_cave(Cave *cave, int birth_limit, int death_limit) {
  int new_cells[MAX_SIZE][MAX_SIZE] = {0};

  for (int i = 0; i < cave->rows; i++) {
    for (int j = 0; j < cave->cols; j++) {
      int neighbors = 0;
      for (int di = -1; di <= 1; di++) {
        for (int dj = -1; dj <= 1; dj++) {
          if (di == 0 && dj == 0)
            continue;
          int ni = i + di, nj = j + dj;
          if (ni < 0 || ni >= cave->rows || nj < 0 || nj >= cave->cols)
            neighbors++;
          else if (cave->cells[ni][nj])
            neighbors++;
        }
      }
      if (cave->cells[i][j]) {
        new_cells[i][j] = (neighbors >= death_limit) ? 0 : 1;
      } else {
        new_cells[i][j] = (neighbors > birth_limit) ? 1 : 0;
      }
    }
  }

  for (int i = 0; i < cave->rows; i++)
    for (int j = 0; j < cave->cols; j++)
      cave->cells[i][j] = new_cells[i][j];
}

Cave *generate_cave(int rows, int cols, int chance) {
  if (rows > MAX_SIZE || cols > MAX_SIZE)
    return NULL;

  Cave *cave = (Cave *)malloc(sizeof(Cave));
  if (!cave)
    return NULL;

  cave->rows = rows;
  cave->cols = cols;
  srand(time(NULL));

  for (int i = 0; i < rows; i++) {
    for (int j = 0; j < cols; j++) {
      cave->cells[i][j] = (rand() % 100) < chance;
    }
  }
  return cave;
}
