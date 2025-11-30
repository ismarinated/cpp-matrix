CC=g++
CFLAGS=-Wall -Werror -Wextra -std=c++17
GFLAGS=-lm -lgtest -pthread

SRC = $(wildcard s21_*.cpp others.cpp)

OBJ = $(SRC:.cpp=.o)

%.o: %.cpp
	$(CC) $(CFLAGS) -c $< -o $@

all: clean s21_matrix_oop.a

s21_matrix_oop.a: $(OBJ)
	ar rcs s21_matrix_oop.a $(OBJ)
	ranlib s21_matrix_oop.a
	rm -rf *.o

test: clean s21_matrix_oop.a	
	$(CC) $(CFLAGS) tests/main_test.cpp s21_matrix_oop.a $(GFLAGS) -o test
	./test

add_coverage_flag:
	$(eval CFLAGS += --coverage)

gcov_report: add_coverage_flag test
	lcov --capture --directory . --output-file coverage.info --no-external
	genhtml coverage.info --output-directory gcov_report
	rm -rf *.gcno *.gcda test *.info

valgrind: test
	valgrind --tool=memcheck --leak-check=yes --track-origins=yes ./test
	rm -rf test

check: valgrind
	cppcheck --enable=all --suppress=missingIncludeSystem --inconclusive --check-config *.cpp *.hpp

clang-format:
	cp ../materials/linters/.clang-format ../src/.clang-format
	clang-format -n tests/*.cpp tests/*.h *.cpp *.h
	rm -f .clang-format

format:
	cp ../materials/linters/.clang-format ../src/.clang-format
	clang-format -i tests/*.cpp tests/*.h *.cpp *.h
	rm -f .clang-format

clean:
	rm -rf *.a gcov_report test *.gcno *.gcda *.info