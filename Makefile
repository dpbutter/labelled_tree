# Makefile for labelled tree tests

CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -O2 -g
INCLUDES = -I.

# Test targets
TESTS = tree_tests random_tree_test test_single

# Default target
all: $(TESTS)

# Build test_single
test_single: test_single.cpp tree.hh test_data.h string_labeller.h test_utils.h
	$(CXX) $(CXXFLAGS) $(INCLUDES) -o test_single test_single.cpp

# Build tree_tests
tree_tests: tree_tests.cpp tree.hh test_data.h string_labeller.h test_utils.h
	$(CXX) $(CXXFLAGS) $(INCLUDES) -o tree_tests tree_tests.cpp

# Build random_tree_test
random_tree_test: random_tree_test.cpp tree.hh test_data.h string_labeller.h test_utils.h
	$(CXX) $(CXXFLAGS) $(INCLUDES) -o random_tree_test random_tree_test.cpp

# Run all tests
test: all
	@echo "=========================================="
	@echo "Running Unit Tests"
	@echo "=========================================="
	./tree_tests
	@echo ""
	@echo "=========================================="
	@echo "Running Random Tree Stress Test (100 ops)"
	@echo "=========================================="
	./random_tree_test 100

# Run extensive random testing
stress: random_tree_test
	@echo "=========================================="
	@echo "Running Extensive Stress Test (1000 ops)"
	@echo "=========================================="
	./random_tree_test 1000

# Run mega stress test
mega-stress: random_tree_test
	@echo "=========================================="
	@echo "Running Mega Stress Test (10000 ops)"
	@echo "=========================================="
	./random_tree_test 10000

# Clean build artifacts
clean:
	rm -f $(TESTS) *.o

# Run with valgrind for memory checking
valgrind: tree_tests random_tree_test
	@echo "Running tree_tests with valgrind..."
	valgrind --leak-check=full --show-leak-kinds=all ./tree_tests
	@echo ""
	@echo "Running random_tree_test with valgrind..."
	valgrind --leak-check=full --show-leak-kinds=all ./random_tree_test 100

# Help
help:
	@echo "Available targets:"
	@echo "  all          - Build all test programs (default)"
	@echo "  test         - Build and run all tests"
	@echo "  stress       - Run stress test with 1000 operations"
	@echo "  mega-stress  - Run stress test with 10000 operations"
	@echo "  valgrind     - Run tests with valgrind memory checker"
	@echo "  clean        - Remove build artifacts"
	@echo "  help         - Show this help message"

.PHONY: all test stress mega-stress clean valgrind help
