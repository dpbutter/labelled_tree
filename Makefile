# Makefile for labelled tree tests

CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -O0 -g -fsanitize=address -fno-omit-frame-pointer
INCLUDES = -I.

# Test targets
TESTS = test_simple claude_tests

# Default target
all: $(TESTS)

# Build test_simple
test_simple: test_simple.cpp tree.hh string_labeller.h
	$(CXX) $(CXXFLAGS) $(INCLUDES) -o test_simple test_simple.cpp

# Build claude_tests
claude_tests: claude_tests.cpp tree.hh string_labeller.h
	$(CXX) $(CXXFLAGS) $(INCLUDES) -o claude_tests claude_tests.cpp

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
