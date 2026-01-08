CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -Werror
LDFLAGS = -lcheck -lm -lpthread
OS := $(shell uname -s)

ifeq ($(OS),Darwin)
	ifneq ($(wildcard /opt/homebrew/include/*),)
		CFLAGS += -I/opt/homebrew/include
		LDFLAGS += -L/opt/homebrew/lib
	else
		CFLAGS += -I/usr/local/include
		LDFLAGS += -L/usr/local/lib
	endif
else ifeq ($(OS),Linux)
	LDFLAGS += -lsubunit -lrt
endif

LIB = s21_decimal.a

.PHONY: all clean test gcov_report style clang cppcheck rebuild 

TEST_SRC = $(wildcard functions/*/test.c) tests.c
UTILS_SRC = $(wildcard utils/decimal/*.c utils/bits/*.c)
LIB_SRC = $(wildcard functions/*/*.c) $(UTILS_SRC)
LIB_SRC := $(filter-out %test.c, $(LIB_SRC))

OBJ = $(LIB_SRC:.c=.o)
TEST_OBJ = $(TEST_SRC:.c=.o)

all: $(LIB)

$(LIB): $(OBJ)
	ar rcs $(LIB) $(OBJ)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

test: $(LIB) $(TEST_OBJ)
	$(CC) $(TEST_OBJ) $(LIB) -o test_runner $(LDFLAGS)
	./test_runner

gcov_report: CFLAGS += --coverage
gcov_report: LDFLAGS += --coverage
gcov_report: clean test
	rm -rf report
	mkdir -p report
	gcovr -r . \
	--html --html-details -o report/index.html \
	--filter 'functions/' \
	--filter 'utils/decimal/' \
	--exclude '.*/test.c'
	@echo "Report generated in report/index.html"

rebuild: clean all

clean:
	rm -rf $(OBJ) $(TEST_OBJ) $(LIB) test_runner
	rm -rf *.gcda *.gcno *.info
	rm -rf ./**/**/*.gcda ./**/**/*.gcno ./**/**/*.info
	rm -rf report

style:
	clang-format -n functions/*/*.c utils/*/*.c  utils/*/*.h *.c *.h

clang:
	clang-format -i functions/*/*.c utils/*/*.c  utils/*/*.h *.c *.h

cppcheck:
	cppcheck --enable=all --std=c11 --suppress=missingIncludeSystem --quiet .