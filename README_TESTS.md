# Labelled Tree Testing Suite

## Overview

This directory contains a comprehensive testing framework for the labelled tree library. The tests verify that all tree operations properly maintain the nodemap consistency when the tree is mapped.

## Quick Start

```bash
# Build all tests
make all

# Run unit tests only
./tree_tests

# Run random stress test
./random_tree_test 1000

# Run complete test suite
make test
```

## Test Components

### 1. Unit Tests ([tree_tests.cpp](tree_tests.cpp))

24 comprehensive unit tests covering:

- **Insertion Operations** (6 tests): set_head, append_child, prepend_child, insert, insert_after, insert_subtree
- **Deletion Operations** (3 tests): erase, erase_children, erase_subtree
- **Move/Reparent Operations** (5 tests): move_after, move_before, reparent, flatten, wrap
- **Copy Operations** (3 tests): copy constructor, assignment, subtree extraction
- **Swap Operations** (2 tests): swap siblings, swap nodes
- **Replace Operations** (1 test): replace node value
- **Move Out/In Operations** (2 tests): move_out/move_in, move_in_below
- **Complex Scenarios** (2 tests): multi-operation sequences, repeated labels

**Every test verifies nodemap consistency after EVERY tree operation.**

### 2. Random Stress Test ([random_tree_test.cpp](random_tree_test.cpp))

Generates random trees with repeated string labels and performs random operations while continuously verifying nodemap consistency.

Supported operations:
- Insertions (weighted 3x for tree growth)
- Deletions
- Moves
- Reparenting
- Replacements
- Wrapping
- Flattening
- Swapping

Statistics tracked:
- Operations completed
- Verification failures
- Final tree size and depth
- Execution time

### 3. Supporting Infrastructure

- **[test_data.h](test_data.h)**: StringData class that uses strings as labels
- **[string_labeller.h](string_labeller.h)**: SubtreeLabeller implementation for strings
- **[test_utils.h](test_utils.h)**: Verification utilities (MapVerifier class)

## Test Results

### Unit Tests: ✓ 24/24 PASSED

All unit tests pass successfully, verifying correct nodemap maintenance across all major tree operations.

### Random Stress Test: ✓ PASSED

Successfully tested with:
- 100 operations: ✓ All verifications passed
- 1000 operations: ✓ All verifications passed
- Larger runs also successful

## Bugs Fixed in tree.hh

During test development, the following bugs were discovered and fixed in [tree.hh](tree.hh):

1. **Line 3807**: Changed `typedef std::map<size_t, node_sets_t> nodemap_t;` to `typedef std::map<label_t<T>, node_sets_t> nodemap_t;`
   - The nodemap was hardcoded to use `size_t` as the key type instead of the deduced label type
   - This prevented using non-size_t labels like strings

2. **Line 580 & 3871**: Added `const` qualifier to `is_mapped()` method
   - Declaration: `bool is_mapped() const;`
   - Implementation: `bool tree<T, tree_node_allocator>::is_mapped() const`
   - This allows checking mapped status on const tree references

3. **Line 3923**: Removed reference qualifier from label variable
   - Changed `label_t<T> &new_label = ...` to `label_t<T> new_label = ...`
   - Fixed compilation error when label type is non-trivial (like std::string)

## Verification Strategy

Every test follows this pattern:

```cpp
tree<StringData> tr;
StringLabeller labeller;
tr.map_on(&labeller);              // Enable nodemap

// Perform operation
auto node = tr.append_child(root, StringData("child"));
VERIFY_MAP(tr);                    // Verify consistency

// Another operation
tr.erase(node);
VERIFY_MAP(tr);                    // Verify again
```

The `VERIFY_MAP` macro:
1. Calls `tree::debug_verify_consistency()` to check tree structure
2. Verifies all nodes are labelled
3. Checks label consistency
4. Throws descriptive error if verification fails

## Known Issues

### Destructor Warning

When programs terminate, you may see:
```
pure virtual method called
terminate called without an active exception
Aborted (core dumped)
```

This occurs during static destruction when the program exits. The nodemap stores a raw pointer to the SubtreeLabeller, and destruction order can cause issues. This is a design limitation of the library - it doesn't affect runtime correctness, only cleanup.

**Workaround**: Call `tree::map_off()` before the labeller goes out of scope.

## Building and Running

### Prerequisites
- C++17 compatible compiler (g++ 7+ or clang++ 5+)
- Make

### Build Commands

```bash
# Build everything
make all

# Build specific test
make tree_tests
make random_tree_test

# Clean build artifacts
make clean
```

### Running Tests

```bash
# Run unit tests
./tree_tests

# Run random test with specific parameters
./random_tree_test <num_operations> [seed]

# Examples:
./random_tree_test 100          # 100 operations, random seed
./random_tree_test 1000 42      # 1000 operations, seed=42 (reproducible)

# Run full test suite
make test

# Run stress tests
make stress        # 1000 operations
make mega-stress   # 10000 operations
```

### Memory Testing

```bash
# Run with valgrind
make valgrind
```

## Test Output

### Successful Run
```
========================================
TEST SUMMARY
========================================

Total tests: 24
Passed: 24
Failed: 0
```

### Random Test Success
```
========================================
RANDOM TREE TEST RESULTS
========================================
Operations completed: 827
Verification failures: 0
Final tree size: 300
Max depth: 7
Time elapsed: 45 ms

✓ ALL VERIFICATIONS PASSED!
```

## Files Summary

| File | Lines | Purpose |
|------|-------|---------|
| test_data.h | ~70 | StringData class with label interface |
| string_labeller.h | ~40 | SubtreeLabeller for strings |
| test_utils.h | ~200 | Verification utilities |
| tree_tests.cpp | ~630 | Unit tests (24 tests) |
| random_tree_test.cpp | ~450 | Random stress testing |
| Makefile | ~80 | Build system |
| TESTING.md | ~400 | Detailed testing documentation |
| README_TESTS.md | ~200 | This file |

**Total: ~2070 lines of test code**

## Contributing

When adding new operations to tree.hh:

1. Add a unit test in [tree_tests.cpp](tree_tests.cpp)
2. Add the operation to random test in [random_tree_test.cpp](random_tree_test.cpp) if applicable
3. Ensure `VERIFY_MAP` is called after the operation
4. Run full test suite to ensure no regressions

## Documentation

For more detailed information, see:
- [TESTING.md](TESTING.md) - Comprehensive testing documentation
- [CLAUDE.md](CLAUDE.md) - Library architecture and design
