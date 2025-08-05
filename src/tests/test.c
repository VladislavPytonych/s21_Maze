
#include <check.h>
#include <stdio.h>
#include <stdlib.h>

#include "../cave_generator.h"
#include "../cave_io.h"
#include "../maze_generator.h"
#include "../maze_io.h"
#include "../solver.h"

void free_maze(Maze *maze) {
  for (int i = 0; i < maze->rows; i++) {
    free(maze->vertical_walls[i]);
    free(maze->horizontal_walls[i]);
  }
  free(maze->vertical_walls);
  free(maze->horizontal_walls);
  free(maze);
}

START_TEST(test_maze_generator) {
  Maze *maze = generate_maze(10, 10);
  ck_assert_ptr_nonnull(maze);
  ck_assert_int_eq(maze->rows, 10);
  ck_assert_int_eq(maze->cols, 10);
  for (int i = 0; i < 10; ++i) {
    for (int j = 0; j < 10; ++j) {
      ck_assert(maze->vertical_walls[i][j] == 1 ||
                maze->vertical_walls[i][j] == 0);
      ck_assert(maze->horizontal_walls[i][j] == 1 ||
                maze->horizontal_walls[i][j] == 0);
    }
  }
  free_maze(maze);
}
END_TEST

START_TEST(test_maze_io) {
  Maze *maze = generate_maze(10, 10);
  save_maze(maze, "mazes/test_maze");
  Maze *loaded_maze = load_maze("mazes/test_maze");
  ck_assert_ptr_nonnull(loaded_maze);
  ck_assert_int_eq(loaded_maze->rows, maze->rows);
  ck_assert_int_eq(loaded_maze->cols, maze->cols);
  for (int i = 0; i < 10; ++i) {
    for (int j = 0; j < 10; ++j) {
      ck_assert_int_eq(maze->vertical_walls[i][j],
                       loaded_maze->vertical_walls[i][j]);
      ck_assert_int_eq(maze->horizontal_walls[i][j],
                       loaded_maze->horizontal_walls[i][j]);
    }
  }
  free(maze);
  free(loaded_maze);
}
END_TEST

START_TEST(maze_export) {
  int vert[] = {0, 0, 0, 1, 0, 0, 0, 1, 1, 1, 0, 0, 0, 1, 1, 0, 0, 0, 0, 1,
                1, 1, 0, 1, 1, 1, 0, 1, 1, 1, 1, 0, 0, 0, 0, 1, 1, 1, 1, 1,
                1, 1, 1, 0, 1, 0, 1, 0, 1, 1, 1, 1, 0, 1, 0, 1, 1, 1, 0, 1,
                1, 0, 1, 0, 1, 0, 1, 1, 1, 1, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1,
                1, 0, 1, 1, 0, 1, 0, 1, 1, 1, 0, 1, 0, 0, 1, 1, 1, 0, 0, 1};
  int hor[] = {0, 1, 1, 1, 0, 1, 1, 1, 0, 0, 0, 1, 1, 1, 0, 0, 0, 1, 0, 0,
               0, 0, 0, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 1, 0, 1, 0, 0, 1, 0,
               0, 0, 0, 1, 0, 1, 1, 0, 0, 0, 0, 0, 1, 0, 1, 0, 0, 0, 0, 0,
               0, 0, 1, 1, 0, 1, 0, 1, 0, 0, 0, 1, 0, 0, 1, 0, 0, 0, 1, 1,
               0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1};

  Maze *maze = (Maze *)malloc(sizeof(Maze));

  maze->rows = 10, maze->cols = 10;
  maze->vertical_walls = malloc(maze->rows * sizeof(int *));
  maze->horizontal_walls = malloc(maze->rows * sizeof(int *));
  for (int i = 0; i < maze->rows; i++) {
    maze->vertical_walls[i] = malloc(maze->cols * sizeof(int));
    maze->horizontal_walls[i] = malloc(maze->cols * sizeof(int));
  }
  for (int i = 0; i < maze->rows; i++) {
    for (int j = 0; j < maze->cols; j++) {
      maze->vertical_walls[i][j] = vert[i * maze->rows + j];
      maze->horizontal_walls[i][j] = hor[i * maze->rows + j];
    }
  }

  save_maze(maze, "mazes/test_maze2");

  Maze *export = load_maze("mazes/test_maze2");
  ck_assert_ptr_nonnull(export);
  ck_assert_int_eq(maze->rows, export->rows);
  ck_assert_int_eq(maze->cols, export->cols);

  for (int i = 0; i < maze->rows; ++i) {
    for (int j = 0; j < maze->cols; ++j) {
      ck_assert_int_eq(maze->vertical_walls[i][j],
                       export->vertical_walls[i][j]);
      ck_assert_int_eq(maze->horizontal_walls[i][j],
                       export->horizontal_walls[i][j]);
    }
  }
}
END_TEST

START_TEST(s21_maze_import) {
  int ref_rows = 10;
  int ref_cols = 10;
  int ref_maze_vert[] = {0, 0, 1, 0, 0, 0, 0, 1, 0, 1, 0, 1, 1, 1, 0, 0, 0,
                         1, 1, 1, 1, 0, 1, 0, 0, 1, 1, 1, 1, 1, 1, 0, 0, 1,
                         0, 0, 1, 0, 1, 1, 0, 0, 1, 0, 1, 0, 1, 0, 1, 1, 1,
                         0, 0, 0, 0, 1, 1, 0, 1, 1, 0, 0, 0, 1, 1, 0, 0, 1,
                         0, 1, 0, 0, 0, 0, 1, 0, 1, 1, 0, 1, 1, 0, 0, 0, 1,
                         1, 1, 0, 0, 1, 0, 1, 0, 1, 0, 1, 0, 0, 0, 1};
  int ref_maze_hor[] = {0, 1, 0, 0, 0, 1, 1, 1, 0, 0, 1, 1, 0, 0, 1, 1, 1,
                        0, 0, 0, 0, 0, 1, 1, 1, 0, 0, 0, 0, 0, 0, 1, 1, 0,
                        0, 1, 0, 0, 1, 0, 1, 0, 1, 1, 1, 0, 1, 1, 1, 0, 0,
                        1, 1, 1, 0, 1, 0, 0, 0, 0, 1, 1, 0, 1, 0, 0, 1, 0,
                        1, 1, 0, 1, 1, 1, 1, 0, 0, 0, 1, 0, 1, 0, 1, 0, 0,
                        0, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1};

  Maze *maze = load_maze("mazes/maze_1");
  ck_assert_ptr_nonnull(maze);
  ck_assert_int_eq(maze->rows, ref_rows);
  ck_assert_int_eq(maze->cols, ref_cols);
  for (int i = 0; i < ref_rows; i++) {
    for (int j = 0; j < ref_cols; j++) {
      ck_assert_int_eq(ref_maze_vert[i * ref_rows + j],
                       maze->vertical_walls[i][j]);
      ck_assert_int_eq(ref_maze_hor[i * ref_rows + j],
                       maze->horizontal_walls[i][j]);
    }
  }
  free_maze(maze);
}
END_TEST

START_TEST(s21_incorrect_mazefile1) {
  Maze *maze = load_maze(NULL);
  ck_assert_ptr_null(maze);
  save_maze(maze, NULL);
  free(maze);
}
END_TEST

START_TEST(s21_incorrect_mazefile2) {
  Maze *maze = load_maze("mazes/bad_maze_1");
  ck_assert_ptr_null(maze);
  free(maze);
}
END_TEST

START_TEST(s21_incorrect_mazefile3) {
  Maze *maze = load_maze("mazes/bad_maze_2");
  ck_assert_ptr_null(maze);
  free(maze);
}
END_TEST

START_TEST(s21_incorrect_mazefile4) {
  Maze *maze = load_maze("mazes/bad_maze_3");
  ck_assert_ptr_null(maze);
  free(maze);
}
END_TEST

START_TEST(s21_incorrect_mazefile5) {
  Maze *maze = load_maze("mazes/bad_maze_4");
  ck_assert_ptr_null(maze);
  free(maze);
}
END_TEST

START_TEST(s21_solve_maze) {
  Maze *maze = load_maze("mazes/maze_3");
  int **visited = (int **)malloc(maze->rows * sizeof(int *));
  for (int i = 0; i < maze->rows; i++) {
    visited[i] = (int *)malloc(maze->cols * sizeof(int));
    for (int j = 0; j < maze->cols; j++) {
      visited[i][j] = 0;
    }
  }
  Point start = {2, 3};
  Point end = {10, 15};
  int path_length = 0;
  Point *path = (Point *)malloc(maze->rows * maze->cols * sizeof(Point));
  int right_path[] = {
      10, 15, 10, 14, 9,  14, 8,  14, 7,  14, 7,  15, 7,  16, 7,  17, 7,
      18, 7,  19, 6,  19, 6,  18, 6,  17, 6,  16, 6,  15, 6,  14, 6,  13,
      7,  13, 8,  13, 9,  13, 10, 13, 11, 13, 12, 13, 13, 13, 14, 13, 15,
      13, 16, 13, 17, 13, 17, 14, 17, 15, 17, 16, 17, 17, 17, 18, 17, 19,
      18, 19, 18, 18, 18, 17, 18, 16, 18, 15, 18, 14, 18, 13, 18, 12, 18,
      11, 18, 10, 19, 10, 19, 9,  19, 8,  18, 8,  17, 8,  16, 8,  15, 8,
      14, 8,  13, 8,  12, 8,  12, 7,  12, 6,  12, 5,  11, 5,  10, 5,  9,
      5,  8,  5,  7,  5,  7,  4,  6,  4,  6,  5,  6,  6,  6,  7,  6,  8,
      6,  9,  5,  9,  4,  9,  3,  9,  3,  10, 2,  10, 2,  9,  2,  8,  2,
      7,  2,  6,  2,  5,  2,  4,  1,  4,  0,  4,  0,  3,  0,  2,  0,  1,
      0,  0,  1,  0,  1,  1,  1,  2,  1,  3,  2,  3};

  solve(maze, visited, start, end, path, &path_length);
  for (int i = 0; i < path_length; i++) {
    ck_assert_int_eq(right_path[i * 2], path[i].x);
    ck_assert_int_eq(right_path[i * 2 + 1], path[i].y);
  }
  free_maze(maze);
}
END_TEST

START_TEST(s21_solve_and_print_maze) {
  Maze *maze = generate_maze(10, 10);
  save_maze(maze, "mazes/test_maze");
  find_path("mazes/test_maze", 0, 0, 9, 9);
  free_maze(maze);
}
END_TEST

START_TEST(test_cave_generator) {
  Cave *cave = generate_cave(10, 10, 50);
  ck_assert_ptr_nonnull(cave);
  ck_assert_int_eq(cave->rows, 10);
  ck_assert_int_eq(cave->cols, 10);

  // Test that cells are properly initialized with birth chance
  int alive_cells = 0;
  for (int i = 0; i < cave->rows; i++) {
    for (int j = 0; j < cave->cols; j++) {
      ck_assert(cave->cells[i][j] == 0 || cave->cells[i][j] == 1);
      if (cave->cells[i][j] == 1)
        alive_cells++;
    }
  }

  // Check if birth chance roughly corresponds to the percentage of alive cells
  float alive_percentage = (float)alive_cells / (cave->rows * cave->cols) * 100;
  ck_assert(alive_percentage >= 30 &&
            alive_percentage <= 70); // Allow for some randomness

  free(cave);
}
END_TEST

START_TEST(test_cave_update) {
  Cave *cave = generate_cave(10, 10, 50);
  ck_assert_ptr_nonnull(cave);

  // Initialize with a known pattern
  for (int i = 0; i < cave->rows; i++) {
    for (int j = 0; j < cave->cols; j++) {
      cave->cells[i][j] = (i + j) % 2; // Checkerboard pattern
    }
  }

  update_cave(cave, 4, 4); // Test with birth_limit=4, death_limit=4

  // Verify that each cell is still either 0 or 1 after update
  for (int i = 0; i < cave->rows; i++) {
    for (int j = 0; j < cave->cols; j++) {
      ck_assert(cave->cells[i][j] == 0 || cave->cells[i][j] == 1);
    }
  }

  free(cave);
}
END_TEST

START_TEST(test_cave_io) {
  Cave *cave = generate_cave(10, 10, 50);
  ck_assert_ptr_nonnull(cave);

  // Set a specific pattern for testing
  for (int i = 0; i < cave->rows; i++) {
    for (int j = 0; j < cave->cols; j++) {
      cave->cells[i][j] = (i == j) ? 1 : 0; // Diagonal pattern
    }
  }

  // Test save and load
  save_cave(cave, "caves/test_cave.txt");
  Cave *loaded_cave = load_cave("caves/test_cave.txt");
  ck_assert_ptr_nonnull(loaded_cave);
  ck_assert_int_eq(loaded_cave->rows, cave->rows);
  ck_assert_int_eq(loaded_cave->cols, cave->cols);

  // Compare all cells
  for (int i = 0; i < cave->rows; i++) {
    for (int j = 0; j < cave->cols; j++) {
      ck_assert_int_eq(cave->cells[i][j], loaded_cave->cells[i][j]);
    }
  }

  free(cave);
  free(loaded_cave);
}
END_TEST

START_TEST(test_cave_invalid_file) {
  Cave *cave = load_cave(NULL);
  ck_assert_ptr_null(cave);

  cave = load_cave("caves/nonexistent_file.txt");
  ck_assert_ptr_null(cave);

  free(cave);
}
END_TEST

START_TEST(test_print_cave) {
  Cave *cave = generate_cave(3, 3, 50);
  ck_assert_ptr_nonnull(cave);

  for (int i = 0; i < cave->rows; i++) {
    for (int j = 0; j < cave->cols; j++) {
      cave->cells[i][j] = (i + j) % 2;
    }
  }

  print_cave(cave);

  free(cave);
}
END_TEST

START_TEST(s21_cave_incorrect_filename) {
  Cave *cave = load_cave(NULL);
  ck_assert_msg(cave == NULL, "Wrong filename");
  free(cave);
}
END_TEST

START_TEST(s21_cave_import) {
  Cave *cave = generate_cave(10, 10, 50);
  ck_assert_ptr_nonnull(cave);

  for (int i = 0; i < cave->rows; i++) {
    for (int j = 0; j < cave->cols; j++) {
      cave->cells[i][j] = (i + j) % 2; // Checkerboard pattern
    }
  }

  save_cave(cave, "caves/import_test.txt");
  Cave *imported_cave = load_cave("caves/import_test.txt");

  // Test imported cave
  ck_assert_ptr_nonnull(imported_cave);
  ck_assert_int_eq(imported_cave->rows, cave->rows);
  ck_assert_int_eq(imported_cave->cols, cave->cols);

  // Compare cells
  for (int i = 0; i < cave->rows; i++) {
    for (int j = 0; j < cave->cols; j++) {
      ck_assert_int_eq(cave->cells[i][j], imported_cave->cells[i][j]);
    }
  }

  free(cave);
  free(imported_cave);
}
END_TEST

Suite *test_maze(void) {
  Suite *s = suite_create("\033[45m-=MAZE=-\033[0m");
  TCase *tc = tcase_create("maze");

  tcase_add_test(tc, test_maze_generator);
  tcase_add_test(tc, test_maze_io);
  tcase_add_test(tc, maze_export);
  tcase_add_test(tc, test_cave_generator);
  tcase_add_test(tc, test_cave_update);
  tcase_add_test(tc, test_cave_invalid_file);
  tcase_add_test(tc, s21_maze_import);
  tcase_add_test(tc, s21_incorrect_mazefile1);
  tcase_add_test(tc, s21_incorrect_mazefile2);
  tcase_add_test(tc, s21_incorrect_mazefile3);
  tcase_add_test(tc, s21_incorrect_mazefile4);
  tcase_add_test(tc, s21_incorrect_mazefile5);
  tcase_add_test(tc, s21_solve_maze);
  tcase_add_test(tc, s21_solve_and_print_maze);
  tcase_add_test(tc, s21_cave_incorrect_filename);
  tcase_add_test(tc, test_print_cave);
  tcase_add_test(tc, s21_cave_import);

  suite_add_tcase(s, tc);
  return s;
}

int main() {
  int failed = 0;
  int runned = 0;
  Suite *maze_test[] = {test_maze(), NULL};

  for (int i = 0; maze_test[i] != NULL; i++) {
    SRunner *sr = srunner_create(maze_test[i]);
    srunner_set_fork_status(sr, CK_NOFORK);
    srunner_run_all(sr, CK_NORMAL);
    failed += srunner_ntests_failed(sr);
    runned += srunner_ntests_run(sr);
    srunner_free(sr);
  }

  printf("\033[41m========= FAILED : %-3d =========\033[0m\n", failed);
  printf("\033[42m\033[30m========= SUCCESS: %-3d =========\033[0m\n",
         runned - failed);
  return failed == 0 ? 0 : 1;
}
