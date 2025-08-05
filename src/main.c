#include <stdio.h>
#include <stdlib.h>

#include "cave_generator.h"
#include "cave_io.h"
#include "maze_generator.h"
#include "maze_io.h"
#include "solver.h"

int main() {
  printf("Maze and Cave Generator\n");
  printf("1. Load maze from file\n");
  printf("2. Generate new maze\n");
  printf("3. Load cave from file\n");
  printf("4. Generate new cave\n");
  printf("5. Solve the maze from file\n");
  printf("6. Exit\n");

  int choice, start_x, start_y, end_x, end_y;
  char filename[256];

  while (1) {
    printf("\nEnter your choice: ");
    if (scanf("%d", &choice) != 1) {
      while (getchar() != '\n')
        ;
      printf("Invalid input. Please enter a number.\n");
      continue;
    }

    switch (choice) {
    case 1: {
      printf("Enter maze file name: ");
      if (scanf("%s", filename) != 1)
        continue;
      Maze *maze = load_maze(filename);
      if (maze) {
        print_maze(maze, NULL, 0);
        free(maze);
      }
      break;
    }
    case 2: {
      int rows, cols;
      printf("Enter maze dimensions (rows cols): ");
      if (scanf("%d %d", &rows, &cols) != 2)
        continue;
      if (rows > 0 && cols > 0 && rows <= MAX_SIZE && cols <= MAX_SIZE) {
        Maze *maze = generate_maze(rows, cols);
        if (maze) {
          print_maze(maze, NULL, 0);
          printf("Save maze? (y/n): ");
          char save;
          if (scanf(" %c", &save) != 1)
            continue;
          if (save == 'y') {
            printf("Enter filename: ");
            if (scanf("%s", filename) != 1)
              continue;
            save_maze(maze, filename);
          }
          free(maze);
        }
      } else {
        printf("Invalid dimensions. Maximum size is %dx%d\n", MAX_SIZE,
               MAX_SIZE);
      }
      break;
    }
    case 3: {
      printf("Enter cave file name: ");
      if (scanf("%s", filename) != 1)
        continue;
      Cave *cave = load_cave(filename);
      if (cave) {
        print_cave(cave);
        free(cave);
      }
      break;
    }
    case 4: {
      int rows, cols, chance;
      printf("Enter cave dimensions (rows cols): ");
      if (scanf("%d %d", &rows, &cols) != 2)
        continue;
      printf("Enter initialization chance (0-100): ");
      if (scanf("%d", &chance) != 1)
        continue;
      if (rows > 0 && cols > 0 && rows <= MAX_SIZE && cols <= MAX_SIZE) {
        Cave *cave = generate_cave(rows, cols, chance);
        if (cave) {
          print_cave(cave);
          printf("Save cave? (y/n): ");
          char save;
          if (scanf(" %c", &save) != 1)
            continue;
          if (save == 'y') {
            printf("Enter filename: ");
            if (scanf("%s", filename) != 1)
              continue;
            save_cave(cave, filename);
          }
          free(cave);
        }
      } else {
        printf("Invalid dimensions. Maximum size is %dx%d\n", MAX_SIZE,
               MAX_SIZE);
      }
      break;
    }
    case 5:
      printf("Enter maze file name: ");
      if (scanf("%s", filename) != 1)
        continue;
      printf("Enter starting point (row col): ");
      if (scanf("%d %d", &start_x, &start_y) != 2)
        continue;
      printf("Enter ending point (row col): ");
      if (scanf("%d %d", &end_x, &end_y) != 2)
        continue;
      find_path(filename, start_x, start_y, end_x, end_y);
      break;
    case 6:
      printf("Goodbye!\n");
      return 0;
    default:
      printf("Invalid choice. Please try again.\n");
    }
  }

  return 0;
}