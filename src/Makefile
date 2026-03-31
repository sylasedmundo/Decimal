CC = gcc
CFLAGS = -Wall -Werror -Wextra -std=c11 -D__linux__
AR = ar
ARFLAGS = rcs

LIB_NAME = s21_decimal.a
SRC = s21_helpers.c s21_comparison.c s21_conversion.c s21_arithmetic.c s21_other.c s21_binary.c
OBJ = $(SRC:.c=.o)
HEADER = s21_decimal.h

TEST_DIR = test
CHECK_FLAGS = -lcheck -lsubunit -lm -lpthread -lrt
GCOV_FLAGS = --coverage -g -O0
COV_DIR = coverage_report

.PHONY: all clean clean_coverage test gcov_report rebuild

all: $(LIB_NAME)

$(LIB_NAME): $(OBJ)
	$(AR) $(ARFLAGS) $@ $^
	@echo "$(LIB_NAME) created"

%.o: %.c $(HEADER)
	$(CC) $(CFLAGS) -c $< -o $@

test: $(LIB_NAME)
	@echo "Building and running all tests..."
	$(CC) $(CFLAGS) $(TEST_DIR)/test_helpers.c    -L. $(LIB_NAME) $(CHECK_FLAGS) -o test_helpers
	$(CC) $(CFLAGS) $(TEST_DIR)/test_comparison.c -L. $(LIB_NAME) $(CHECK_FLAGS) -o test_comparison
	$(CC) $(CFLAGS) $(TEST_DIR)/test_conversion.c -L. $(LIB_NAME) $(CHECK_FLAGS) -o test_conversion
	$(CC) $(CFLAGS) $(TEST_DIR)/test_arithmetic.c -L. $(LIB_NAME) $(CHECK_FLAGS) -o test_arithmetic
	$(CC) $(CFLAGS) $(TEST_DIR)/test_other.c      -L. $(LIB_NAME) $(CHECK_FLAGS) -o test_other
	$(CC) $(CFLAGS) $(TEST_DIR)/test_binary.c     -L. $(LIB_NAME) $(CHECK_FLAGS) -o test_binary
	@echo "========== Running all tests =========="
	./test_helpers
	./test_comparison
	./test_conversion
	./test_arithmetic
	./test_other
	./test_binary

gcov_report: clean_coverage
	@echo "Building with coverage..."
	$(CC) $(GCOV_FLAGS) $(CFLAGS) $(SRC) $(TEST_DIR)/test_helpers.c    $(CHECK_FLAGS) -o test_cov_helpers
	$(CC) $(GCOV_FLAGS) $(CFLAGS) $(SRC) $(TEST_DIR)/test_comparison.c $(CHECK_FLAGS) -o test_cov_comparison
	$(CC) $(GCOV_FLAGS) $(CFLAGS) $(SRC) $(TEST_DIR)/test_conversion.c $(CHECK_FLAGS) -o test_cov_conversion
	$(CC) $(GCOV_FLAGS) $(CFLAGS) $(SRC) $(TEST_DIR)/test_arithmetic.c $(CHECK_FLAGS) -o test_cov_arithmetic
	$(CC) $(GCOV_FLAGS) $(CFLAGS) $(SRC) $(TEST_DIR)/test_other.c      $(CHECK_FLAGS) -o test_cov_other
	$(CC) $(GCOV_FLAGS) $(CFLAGS) $(SRC) $(TEST_DIR)/test_binary.c     $(CHECK_FLAGS) -o test_cov_binary
	@echo "Running tests with coverage..."
	./test_cov_helpers
	./test_cov_comparison
	./test_cov_conversion
	./test_cov_arithmetic
	./test_cov_other
	./test_cov_binary
	lcov --capture --directory . --output-file coverage_all.info
	lcov --extract coverage_all.info "*/s21_*.c" -o coverage.info
	genhtml coverage.info --output-directory $(COV_DIR)
	@echo "========== Open $(COV_DIR)/index.html =========="
	rm -f coverage_all.info test_cov_*

clean_coverage:
	rm -f *.gcno *.gcda *.gcov
	rm -f test_cov_* coverage.info coverage_all.info
	rm -rf $(COV_DIR)

clean: clean_coverage
	rm -f *.o *.a
	rm -f test_helpers test_comparison test_conversion test_arithmetic test_other test_binary
	@echo "Clean complete"

rebuild: clean all