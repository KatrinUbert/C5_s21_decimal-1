CC = gcc
CFLAGS = -Wall -Werror -Wextra -std=gnu11
LDFLAGS = -lcheck -lm -lpthread
LIBRARY = s21_decimal.a
SRC = $(shell find . -type f -name '*.c' ! -path './tests/*')
OBJECTS = $(SRC:.c=.o)
TESTS = $(shell find tests -type f -name 'test_*.c')
TESTS_OBJECTS = $(TESTS:.c=.o)
MAIN_PROJECT=$(shell find . -type f -name '*.c' -o -name '*.h')

ifeq ($(shell uname), Darwin)
	LDFLAGS = -lcheck -lm -lpthread
	OPEN = open
else
	LDFLAGS = -lcheck -lsubunit -lm
	OPEN = xdg-open
endif

all: clean $(LIBRARY)

$(LIBRARY): $(OBJECTS)
	ar rcs $@ $(OBJECTS)

test: $(TESTS_OBJECTS) $(LIBRARY)
	$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS)
	./$@

.c.o:
	$(CC) -c $(CFLAGS) $< -o $@

gcov_report: $(SRC) $(TESTS)
	$(CC) --coverage $^ -o $@ $(LDFLAGS)
	./$@
	lcov -t "$@" -o $@.info -c -d .
	genhtml -o report $@.info
	$(OPEN) ./report/index.html

clang-check:
	clang-format -style=Google -n $(MAIN_PROJECT)

clang:
	clang-format -style=Google -i $(MAIN_PROJECT)

clean:
	rm -rf $(shell find . -type f -name '*.o')
	rm -rf *.o  *.gcno
	rm -rf *.a  *.gcda
	rm -rf *.info *.gcov
	rm -rf rm -rf ./gcov_report
	rm -rf ./report/

rebuild: clean all

.PHONY: all clean test gcov_report


