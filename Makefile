CFLAGS = -std=c11 -Wall -Wextra -Werror
LDFLAGS = -lcheck -lm -lpthread -lsubunit
LIB = s21_decimal.a

.PHONY: all clean test gcov_build gcov_report format_check leaks

TEST_SRC = $(wildcard functions/*/*_test.c) tests.c
UTILS_SRC = $(wildcard utils/decimal/*.c utils/bits/*.c)
ALL_SRC = $(wildcard functions/*/*.c) $(UTILS_SRC)
SRC = $(filter-out $(TEST_SRC), $(ALL_SRC))
HEADERS = $(wildcard *.h) $(wildcard utils/*/*.h)

OBJ = $(SRC:.c=.o)
TEST_OBJ = $(TEST_SRC:.c=.o)

all: $(LIB)

$(LIB): $(OBJ)
	ar rcs $(LIB) $(OBJ)

%.o: %.c $(HEADERS)
	gcc $(CFLAGS) -c $< -o $@

clean:
	rm -rf $(OBJ) $(TEST_OBJ) $(LIB) test_runner gcov_runner *.gcda *.gcno report/ functions/*/*.gcda functions/*/*.gcno utils/*/*.gcda utils/*/*.gcno

test: $(LIB) $(TEST_OBJ)
	gcc $(TEST_OBJ) $(LIB) -o test_runner $(LDFLAGS)
	./test_runner

leaks: test
	./leaks_test.sh

style:
	clang-format -n functions/*/*.c utils/*/*.c *.c *.h

gcov_build: CFLAGS += --coverage
gcov_build: LDFLAGS += --coverage
gcov_build: $(LIB) $(TEST_OBJ)
	gcc $(TEST_OBJ) $(LIB) -o gcov_runner $(LDFLAGS)

gcov: gcov_build
	./gcov_runner
	rm -rf report
	mkdir report
	gcovr -r . --filter 'functions/' --exclude 'functions/.*_test\.c' --html --html-details -o report/coverage_report.html
	@echo "report: coverage_report.html"