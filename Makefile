CXX ?= g++
CXXFLAGS ?= -std=c++17 -Wall -Wextra -pedantic
INCLUDES := -Isrc
SAN_FLAGS := -fsanitize=address,undefined -fno-omit-frame-pointer

CORE_SRC := src/model.cpp src/validation.cpp src/linked_list.cpp \
	src/csv_loader.cpp src/activity_stack.cpp src/algorithms.cpp \
	src/ranking.cpp src/m1.cpp src/m2.cpp src/scoring.cpp
APP_SRC := src/main.cpp $(CORE_SRC)
TEST_SRC := tests/test_linked_list.cpp $(CORE_SRC)
ALGO_TEST_SRC := tests/test_algorithms.cpp $(CORE_SRC)
M1_TEST_SRC := tests/test_m1.cpp $(CORE_SRC)
M2_TEST_SRC := tests/test_m2.cpp $(CORE_SRC)
SCORING_TEST_SRC := tests/test_scoring.cpp $(CORE_SRC)
STACK_CSV_TEST_SRC := tests/test_stack_csv.cpp $(CORE_SRC)

.PHONY: all build test test-asan clean

all: build

build: app

app: $(APP_SRC)
	$(CXX) $(CXXFLAGS) $(INCLUDES) $(APP_SRC) -o app

test: test_linked_list test_algorithms test_m1 test_m2 test_scoring \
	test_stack_csv
	./test_linked_list
	./test_algorithms
	./test_m1
	./test_m2
	./test_scoring
	./test_stack_csv

test_linked_list: $(TEST_SRC)
	$(CXX) $(CXXFLAGS) $(INCLUDES) $(TEST_SRC) -o test_linked_list

test_algorithms: $(ALGO_TEST_SRC)
	$(CXX) $(CXXFLAGS) $(INCLUDES) $(ALGO_TEST_SRC) -o test_algorithms

test_m1: $(M1_TEST_SRC)
	$(CXX) $(CXXFLAGS) $(INCLUDES) $(M1_TEST_SRC) -o test_m1

test_m2: $(M2_TEST_SRC)
	$(CXX) $(CXXFLAGS) $(INCLUDES) $(M2_TEST_SRC) -o test_m2

test_scoring: $(SCORING_TEST_SRC)
	$(CXX) $(CXXFLAGS) $(INCLUDES) $(SCORING_TEST_SRC) -o test_scoring

test_stack_csv: $(STACK_CSV_TEST_SRC)
	$(CXX) $(CXXFLAGS) $(INCLUDES) $(STACK_CSV_TEST_SRC) -o test_stack_csv

test-asan: $(TEST_SRC) $(ALGO_TEST_SRC) $(M1_TEST_SRC) $(M2_TEST_SRC) $(SCORING_TEST_SRC) $(STACK_CSV_TEST_SRC)
	$(CXX) $(CXXFLAGS) $(SAN_FLAGS) $(INCLUDES) $(TEST_SRC) -o test_linked_list_asan
	$(CXX) $(CXXFLAGS) $(SAN_FLAGS) $(INCLUDES) $(ALGO_TEST_SRC) -o test_algorithms_asan
	$(CXX) $(CXXFLAGS) $(SAN_FLAGS) $(INCLUDES) $(M1_TEST_SRC) -o test_m1_asan
	$(CXX) $(CXXFLAGS) $(SAN_FLAGS) $(INCLUDES) $(M2_TEST_SRC) -o test_m2_asan
	$(CXX) $(CXXFLAGS) $(SAN_FLAGS) $(INCLUDES) $(SCORING_TEST_SRC) -o test_scoring_asan
	$(CXX) $(CXXFLAGS) $(SAN_FLAGS) $(INCLUDES) $(STACK_CSV_TEST_SRC) -o test_stack_csv_asan
	./test_linked_list_asan
	./test_algorithms_asan
	./test_m1_asan
	./test_m2_asan
	./test_scoring_asan
	./test_stack_csv_asan

clean:
	rm -f app test_linked_list test_linked_list_asan \
		test_algorithms test_algorithms_asan test_m1 test_m1_asan \
		test_m2 test_m2_asan test_scoring test_scoring_asan \
		test_stack_csv test_stack_csv_asan
