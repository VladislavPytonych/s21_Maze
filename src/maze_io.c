#include "maze_io.h"

Maze *load_maze(const char *filename) {
  FILE *file = fopen(filename, "r");
  if (!file)
    return NULL;

  Maze *maze = (Maze *)malloc(sizeof(Maze));
  if (!maze) {
    fclose(file);
    return NULL;
  }

  if (fscanf(file, "%d %d", &maze->rows, &maze->cols) != 2) {
    free(maze);
    fclose(file);
    return NULL;
  }

  // Allocate memory for walls
  maze->vertical_walls = malloc(maze->rows * sizeof(int *));
  maze->horizontal_walls = malloc(maze->rows * sizeof(int *));
  if (!maze->vertical_walls || !maze->horizontal_walls) {
    if (maze->vertical_walls)
      free(maze->vertical_walls);
    if (maze->horizontal_walls)
      free(maze->horizontal_walls);
    free(maze);
    fclose(file);
    return NULL;
  }

  for (int i = 0; i < maze->rows; i++) {
    maze->vertical_walls[i] = malloc(maze->cols * sizeof(int));
    maze->horizontal_walls[i] = malloc(maze->cols * sizeof(int));
    if (!maze->vertical_walls[i] || !maze->horizontal_walls[i]) {
      for (int j = 0; j < i; j++) {
        free(maze->vertical_walls[j]);
        free(maze->horizontal_walls[j]);
      }
      if (maze->vertical_walls[i])
        free(maze->vertical_walls[i]);
      if (maze->horizontal_walls[i])
        free(maze->horizontal_walls[i]);
      free(maze->vertical_walls);
      free(maze->horizontal_walls);
      free(maze);
      fclose(file);
      return NULL;
    }
  }

  // Read vertical walls
  for (int i = 0; i < maze->rows; i++) {
    for (int j = 0; j < maze->cols; j++) {
      if (fscanf(file, "%d", &maze->vertical_walls[i][j]) != 1) {
        for (int k = 0; k < maze->rows; k++) {
          free(maze->vertical_walls[k]);
          free(maze->horizontal_walls[k]);
        }
        free(maze->vertical_walls);
        free(maze->horizontal_walls);
        free(maze);
        fclose(file);
        return NULL;
      }
    }
  }

  // Read horizontal walls
  for (int i = 0; i < maze->rows; i++) {
    for (int j = 0; j < maze->cols; j++) {
      if (fscanf(file, "%d", &maze->horizontal_walls[i][j]) != 1) {
        for (int k = 0; k < maze->rows; k++) {
          free(maze->vertical_walls[k]);
          free(maze->horizontal_walls[k]);
        }
        free(maze->vertical_walls);
        free(maze->horizontal_walls);
        free(maze);
        fclose(file);
        return NULL;
      }
    }
  }

  fclose(file);
  return maze;
}

void save_maze(Maze *maze, const char *filename) {
  FILE *file = fopen(filename, "w");
  if (!file) {
    printf("Error: Could not open file '%s' for writing\n", filename);
    return;
  }

  fprintf(file, "%d %d\n", maze->rows, maze->cols);

  for (int i = 0; i < maze->rows; i++) {
    for (int j = 0; j < maze->cols; j++) {
      fprintf(file, "%d ", maze->vertical_walls[i][j]);
    }
    fprintf(file, "\n");
  }

  for (int i = 0; i < maze->rows; i++) {
    for (int j = 0; j < maze->cols; j++) {
      fprintf(file, "%d ", maze->horizontal_walls[i][j]);
    }
    fprintf(file, "\n");
  }

  fclose(file);
  printf("Maze saved successfully to '%s'\n", filename);
}
