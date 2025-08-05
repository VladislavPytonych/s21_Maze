CC=gcc
CFLAGS= -Werror -Wall -Wextra
TARGET=maze
TST_FLAGS=     -lcheck
SRC_FILES= cave_generator.c  cave_io.c maze_generator.c  maze_io.c  solver.c
MAIN_FILE= main.c
TST_FILES= tests/test.c
FLAGS_COV = -fprofile-arcs -ftest-coverage
TEST := test
DIR := build
REPORT_DIR := report
FILES_ALL := *.c *.h tests/test.c

OS=          $(shell uname -s)

ifeq ($(OS), Linux)
  CFLAGS+=      -D OS_LINUX
  TST_FLAGS+=   -lm -lpthread -lrt -lsubunit -lncurses
endif
ifeq ($(OS), Darwin)
  CFLAGS+=      -D OS_MAC
endif

all: install gcov_report

install: build_dir
	$(CC) $(CFLAGS) $(SRC_FILES) $(MAIN_FILE) -o $(DIR)/$(TARGET)

test: build_dir
	$(CC) $(CFLAGS) $(SRC_FILES) $(TST_FILES) $(TST_FLAGS) -o $(DIR)/$(TEST)
	./$(DIR)/$(TEST)

build_dir:
	mkdir -p $(DIR)

uninstall:
	rm -rf $(DIR) 

gcov_report:
	mkdir -p $(REPORT_DIR)
	@gcc $(FLAGS_COV) $(TST_FILES) $(SRC_FILES) $(TST_FLAGS) -o $(REPORT_DIR)/GcovReport
	@./$(REPORT_DIR)/GcovReport
	@lcov -t "GcovReport" -o $(REPORT_DIR)/GcovReport.info -c -d .
	@lcov -r $(REPORT_DIR)/GcovReport.info '*/tests/*' -o $(REPORT_DIR)/coverage.info
	@genhtml -o report $(REPORT_DIR)/coverage.info
	@open ./$(REPORT_DIR)/index.html

clean:
	rm -rf $(DIR)
	rm -rf *.gcda
	rm -rf *.gcno
	rm -rf $(REPORT_DIR)
	rm -rf *.c.gcov
	rm -rf *.info

clang:
	clang-format -i $(FILES_ALL)
