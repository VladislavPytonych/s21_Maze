
#include "maze_generator.h"

void init_maze(Maze *maze) {
  maze->vertical_walls = malloc(maze->rows * sizeof(int *));
  maze->horizontal_walls = malloc(maze->rows * sizeof(int *));

  for (int i = 0; i < maze->rows; i++) {
    maze->vertical_walls[i] = malloc(maze->cols * sizeof(int));
    maze->horizontal_walls[i] = malloc(maze->cols * sizeof(int));
    for (int j = 0; j < maze->cols; j++) {
      maze->vertical_walls[i][j] = 1;
      maze->horizontal_walls[i][j] = 1;
    }
  }
}

void initialize_sets(int *sets, int cols) {
  for (int i = 0; i < cols; i++) {
    sets[i] = i;
  }
}

void merge_sets(int *sets, int cols, int set1, int set2) {
  for (int i = 0; i < cols; i++) {
    if (sets[i] == set2) {
      sets[i] = set1;
    }
  }
}

void generate_maze_walls(Maze *maze) {
  srand(time(NULL));
  int *sets = malloc(maze->cols * sizeof(int));
  int *next_row_sets = malloc(maze->cols * sizeof(int));
  int next_set = 0;

  // Initialize first row, each cell in its own set
  for (int j = 0; j < maze->cols; j++) {
    sets[j] = next_set++;
  }

  for (int i = 0; i < maze->rows; i++) {
    // Randomly connect cells in the same row
    for (int j = 0; j < maze->cols - 1; j++) {
      if (sets[j] != sets[j + 1] && (rand() % 2 == 0 || i == maze->rows - 1)) {
        maze->vertical_walls[i][j] = 0; // Remove wall
        merge_sets(sets, maze->cols, sets[j], sets[j + 1]);
      } else {
        maze->vertical_walls[i][j] = 1; // Keep wall
      }
    }

    if (i < maze->rows - 1) {
      // Initialize next row sets
      for (int j = 0; j < maze->cols; j++) {
        next_row_sets[j] = -1;
      }

      // Ensure at least one vertical connection for each set
      for (int j = 0; j < maze->cols; j++) {
        int current_set = sets[j];
        int has_connection = 0;

        // Check if this set already has a connection
        for (int k = 0; k < j; k++) {
          if (sets[k] == current_set && maze->horizontal_walls[i][k] == 0) {
            has_connection = 1;
            break;
          }
        }

        // Either force a connection if none exists, or random chance
        if (!has_connection || rand() % 2 == 0) {
          maze->horizontal_walls[i][j] = 0; // Remove wall
          next_row_sets[j] = sets[j];
        } else {
          maze->horizontal_walls[i][j] = 1; // Keep wall
          next_row_sets[j] = next_set++;
        }
      }

      // Copy next row sets to current
      memcpy(sets, next_row_sets, maze->cols * sizeof(int));
    } else {
      // Last row: all horizontal walls must be present
      for (int j = 0; j < maze->cols; j++) {
        maze->horizontal_walls[i][j] = 1;
      }
    }
  }

  free(next_row_sets);
  free(sets);
}

void print_maze(Maze *maze, Point *path, int path_length) {
  printf("%s+%s", BLUE, RESET);
  for (int j = 0; j < maze->cols; j++) {
    printf("%s----%s", BLUE, RESET);
    if (j < maze->cols - 1)
      printf("%s+%s", BLUE, RESET);
  }
  printf("%s+\n%s", BLUE, RESET);

  for (int i = 0; i < maze->rows; i++) {
    printf("%s|%s", BLUE, RESET);
    for (int j = 0; j < maze->cols; j++) {
      int num = 0;
      for (int k = 0; k < path_length; k++) {
        if (path[k].x == i && path[k].y == j) {
          num = path_length - k;
          break;
        }
      }
      if (num) {
        printf("%s%d%s", GREEN, num, RESET);
        int l = 0;
        while (num /= 10)
          l++;
        for (; l - 3 != 0; l++)
          printf(" ");
      } else
        printf("    ");
      if (j < maze->cols - 1)
        printf("%s", maze->vertical_walls[i][j] ? "\033[31m|\033[0m" : " ");
    }

    printf("%s|\n%s", BLUE, RESET);
    if (i < maze->rows - 1) {
      printf("%s+%s", BLUE, RESET);

      for (int j = 0; j < maze->cols; j++) {
        printf("%s",
               maze->horizontal_walls[i][j] ? "\033[31m----\033[0m" : "    ");
        if (j < maze->cols - 1)
          printf("%s+%s", RED, RESET);
      }
      printf("%s+\n%s", BLUE, RESET);
    }
  }

  printf("%s+%s", BLUE, RESET);
  for (int j = 0; j < maze->cols; j++) {
    printf("%s----%s", BLUE, RESET);
    if (j < maze->cols - 1)
      printf("%s+%s", BLUE, RESET);
  }
  printf("%s+\n%s", BLUE, RESET);
}

Maze *generate_maze(int rows, int cols) {
  if (rows > MAX_SIZE || cols > MAX_SIZE)
    return NULL;

  Maze *maze = (Maze *)malloc(sizeof(Maze));
  if (!maze)
    return NULL;

  maze->rows = rows;
  maze->cols = cols;
  init_maze(maze);
  generate_maze_walls(maze);

  return maze;
}
