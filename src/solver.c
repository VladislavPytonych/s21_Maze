#include "solver.h"

int is_valid(int row, int col, int **visited, Maze *maze) {
  return (row >= 0) && (row < maze->rows) && (col >= 0) && (col < maze->cols) &&
         !visited[row][col];
}

int check_wall(int row, int col, int row_dir, int col_dir, Maze *maze,
               Point start) {
  if (row_dir == 0) {
    if (((col_dir == -1) && maze->vertical_walls[row][col] == 0) ||
        ((col_dir == 1) && maze->vertical_walls[start.x][start.y] == 0))
      return 1;
  } else if (col_dir == 0) {
    if (((row_dir == -1) && maze->horizontal_walls[row][col] == 0) ||
        ((row_dir == 1) && maze->horizontal_walls[start.x][start.y] == 0))
      return 1;
  }
  return 0;
}

int solve(Maze *maze, int **visited, Point start, Point end, Point *path,
          int *path_length) {
  if (start.x == end.x && start.y == end.y) {
    path[*path_length] = start;
    (*path_length)++;
    return 1;
  }

  visited[start.x][start.y] = 1;

  int row_dir[] = {0, 1, 0, -1};
  int col_dir[] = {1, 0, -1, 0};

  for (int i = 0; i < 4; i++) {
    int row = start.x + row_dir[i];
    int col = start.y + col_dir[i];
    if (is_valid(row, col, visited, maze) &&
        check_wall(row, col, row_dir[i], col_dir[i], maze, start)) {
      if (solve(maze, visited, (Point){row, col}, end, path, path_length)) {
        path[*path_length] = start;
        (*path_length)++;
        return 1;
      }
    }
  }

  return 0;
}

void find_path(const char *filename, int start_x, int start_y, int end_x,
               int end_y) {
  Maze *maze = load_maze(filename);
  if (!maze) {
    printf("%sAn error occurred while opening the file. Try again%s\n", RED,
           RESET);
    free(maze);
    return;
  }

  int **visited = (int **)malloc(maze->rows * sizeof(int *));
  for (int i = 0; i < maze->rows; i++) {
    visited[i] = (int *)malloc(maze->cols * sizeof(int));
    for (int j = 0; j < maze->cols; j++) {
      visited[i][j] = 0;
    }
  }

  Point start = {start_x, start_y};
  Point end = {end_x, end_y};
  Point *path = (Point *)malloc(maze->rows * maze->cols * sizeof(Point));
  int path_length = 0;

  if (solve(maze, visited, start, end, path, &path_length)) {
    printf("%sThe path has been found!%s\n", GREEN, RESET);
    print_maze(maze, path, path_length);
  } else {
    printf("%sPath not found.%s\n", RED, RESET);
  }

  for (int i = 0; i < maze->rows; i++) {
    free(maze->vertical_walls[i]);
    free(maze->horizontal_walls[i]);
    free(visited[i]);
  }
  free(maze->vertical_walls);
  free(maze->horizontal_walls);
  free(maze);
  free(visited);
  free(path);
}