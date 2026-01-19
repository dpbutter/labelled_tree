# Testing Regime for Labelled Tree Library

This document describes the comprehensive testing framework for the labelled tree library.

## Overview

The testing regime ensures that all tree operations preserve the nodemap consistency property. Every test operation is followed by verification that:
1. The tree structure is internally consistent
2. All nodes are properly labelled
3. The nodemap accurately reflects the tree state

## Test Components

### 1. Test Data Structure ([test_data.h](test_data.h))

**StringData** - A simple test data type that:
- Stores a string value
- Uses the string itself as the label
- Implements the required `is_labelled()` and `label()` interface
- Supports comparison operators for testing

### 2. SubtreeLabeller Implementation ([string_labeller.h](string_labeller.h))

**StringLabeller** - Implements `SubtreeLabeller<StringData>`:
- `get_label()`: Returns the string value of a node
- `label()`: Marks a node as labelled and returns its string value

### 3. Verification Utilities ([test_utils.h](test_utils.h))

**MapVerifier** - Provides comprehensive verification methods:

- `verify_nodemap()`: Verifies nodemap consistency by checking:
  - All labelled nodes have `is_labelled() == true`
  - Node labels match their values
  - All nodes in a mapped tree are labelled

- `verify_tree_structure()`: Calls `debug_verify_consistency()` to check:
  - All internal pointers are valid
  - Parent-child relationships are bidirectional
  - Sibling chains are properly formed

- `verify_all()`: Runs both structure and nodemap verification

- `print_tree()`: Pretty-prints tree structure for debugging

- `get_statistics()`: Returns tree metrics (size, depth, labelled count)

### 4. Unit Tests ([tree_tests.cpp](tree_tests.cpp))

Comprehensive unit tests covering **28 test cases** organized into categories:

#### Insertion Tests (6 tests)
- `test_set_head`: Create tree root
- `test_append_child`: Add children to end
- `test_prepend_child`: Add children to beginning
- `test_insert_sibling`: Insert before a sibling
- `test_insert_after`: Insert after a sibling
- `test_insert_subtree`: Insert a complete subtree

#### Deletion Tests (3 tests)
- `test_erase_node`: Remove single node
- `test_erase_children`: Remove all children of a node
- `test_erase_subtree`: Remove node with all descendants

#### Move and Reparent Tests (5 tests)
- `test_move_after`: Move node to after target
- `test_move_before`: Move node to before target
- `test_reparent`: Move children from one parent to another
- `test_flatten`: Make children become siblings
- `test_wrap`: Wrap node with new parent

#### Copy Tests (3 tests)
- `test_copy_constructor`: Copy entire tree
- `test_assignment`: Assignment operator
- `test_subtree_copy`: Extract and copy subtree

#### Swap Tests (2 tests)
- `test_swap_siblings`: Swap adjacent siblings
- `test_swap_nodes`: Swap arbitrary nodes

#### Replace Tests (1 test)
- `test_replace_node`: Replace node while keeping children

#### Move Out/In Tests (2 tests)
- `test_move_out_in`: Extract subtree and reinsert
- `test_move_in_below`: Insert tree as children

#### Complex Scenario Tests (2 tests)
- `test_complex_operations_sequence`: Multiple operations in sequence
- `test_repeated_labels`: Handle duplicate labels correctly

**Each test:**
1. Creates a mapped tree with `map_on(&labeller)`
2. Performs one or more operations
3. Calls `VERIFY_MAP()` after EVERY operation
4. Validates expected tree state with assertions

### 5. Random Tree Stress Test ([random_tree_test.cpp](random_tree_test.cpp))

**RandomTreeTester** - Generates random trees and operations:

- Uses a pool of strings with intentional repetition (e.g., "alpha", "beta", "gamma")
- Performs random operations:
  - **Insertions** (weighted 3x): append_child, prepend_child, insert, insert_after
  - **Deletions**: erase, erase_children
  - **Moves**: move_before, move_after, move_ontop
  - **Reparenting**: reparent children between nodes
  - **Replacements**: replace node values
  - **Wrapping**: wrap nodes with new parents
  - **Flattening**: make children into siblings
  - **Swapping**: swap node positions

- **Verifies nodemap after EVERY operation**
- Tracks statistics:
  - Operations completed
  - Verification failures
  - Final tree size and depth
  - Execution time

- Provides progress updates every 100 operations
- Handles invalid operations gracefully (e.g., moving node into own subtree)

## Running the Tests

### Build All Tests
```bash
make all
```

### Run Unit Tests Only
```bash
./tree_tests
```

### Run Quick Random Test (100 operations)
```bash
./random_tree_test 100
```

### Run All Tests
```bash
make test
```

### Stress Testing

#### Medium stress (1000 operations, ~1-2 seconds)
```bash
make stress
```

#### Heavy stress (10000 operations, ~10-20 seconds)
```bash
make mega-stress
```

#### Custom stress test
```bash
./random_tree_test <num_operations> [seed]
```

Examples:
```bash
./random_tree_test 5000          # 5000 operations, random seed
./random_tree_test 1000 42       # 1000 operations, reproducible with seed 42
```

### Memory Testing with Valgrind
```bash
make valgrind
```

Runs both test programs with valgrind to check for:
- Memory leaks
- Invalid memory access
- Use of uninitialized values

## Test Verification Strategy

Every test operation follows this pattern:

```cpp
tree<StringData> tr;
StringLabeller labeller;
tr.map_on(&labeller);              // Enable nodemap

auto node = tr.set_head(StringData("root"));
VERIFY_MAP(tr);                     // Verify after operation

tr.append_child(node, StringData("child"));
VERIFY_MAP(tr);                     // Verify after operation

// ... more operations, each followed by VERIFY_MAP()
```

The `VERIFY_MAP()` macro:
1. Calls `MapVerifier::verify_all()`
2. Checks tree structural integrity
3. Verifies nodemap consistency
4. Throws exception with detailed error if verification fails

## What Gets Verified

### Tree Structure Verification
- All node pointers are valid
- Parent-child relationships are bidirectional:
  - If A is parent of B, then B.parent == A
  - If B is child of A, then B is in A's child list
- Sibling chains are properly formed:
  - next_sibling/prev_sibling pointers are consistent
  - Chains terminate properly
- No cycles exist

### Nodemap Verification
- All nodes in a mapped tree have `is_labelled() == true`
- Each node's `label()` matches its value
- Node count is consistent
- (Ideally would verify internal nodemap structure, but this requires access to private members)

## Expected Test Output

### Successful Test Run
```
========================================
Labelled Tree Test Suite
========================================

=== INSERTION TESTS ===
Running test: set_head... PASSED
Running test: append_child... PASSED
...

========================================
TEST SUMMARY
========================================

Total tests: 28
Passed: 28
Failed: 0
```

### Random Test Success
```
Running 1000 random operations...
  Progress: 100 operations, tree size: 45, failures: 0
  Progress: 200 operations, tree size: 67, failures: 0
  ...

========================================
RANDOM TREE TEST RESULTS
========================================
Operations completed: 1000
Verification failures: 0
Final tree size: 123
Max depth: 8
Time elapsed: 245 ms

✓ ALL VERIFICATIONS PASSED!
```

## Testing Philosophy

1. **Verify After Every Operation**: Never batch operations without verification
2. **Use Repeated Labels**: Test nodemap with duplicate string values
3. **Random Testing**: Find edge cases through randomized stress testing
4. **Structural + Semantic**: Verify both tree structure and nodemap semantics
5. **Comprehensive Coverage**: Test all major tree operations
6. **Incremental Verification**: Catch errors at the exact operation that causes them

## Interpreting Failures

### Unit Test Failure
```
Running test: append_child... FAILED
  Error: Assertion failed at line 156: Map verification failed: ...
```
- Indicates which specific operation failed
- Shows line number in test file
- Provides verification error details

### Random Test Failure
```
VERIFICATION FAILED after move_before
  Error: Node label 'alpha' doesn't match value 'beta' at depth 2
  Tree state:
    - root [labelled]
      - child1 [labelled]
        - grandchild [labelled]  <-- Problem here
```
- Shows which random operation caused failure
- Prints tree structure with problematic node highlighted
- Provides tree statistics

## Extending the Tests

To add new test cases:

1. Add test function to [tree_tests.cpp](tree_tests.cpp):
```cpp
void test_my_operation() {
    tree<StringData> tr;
    StringLabeller labeller;
    tr.map_on(&labeller);

    // ... setup tree ...
    VERIFY_MAP(tr);

    // ... perform operation ...
    VERIFY_MAP(tr);

    // ... assertions ...
}
```

2. Register test in `main()`:
```cpp
run_test("my_operation", test_my_operation);
```

3. Rebuild and run:
```bash
make clean && make test
```

## Known Limitations

1. **Internal Nodemap Access**: Cannot directly verify internal nodemap structure (map of vectors of sets) since it's private. Verification is indirect through consistency checks.

2. **Operation Coverage**: Some operations from tree.hh may not be fully tested yet:
   - Merge operations
   - Sort operations
   - Some subtree operations
   - Iterator-specific operations

3. **Commented-out Nodemap Calls**: The tree.hh file has many commented-out nodemap update calls, suggesting the nodemap integration may be incomplete for some operations.

## Future Improvements

1. Add tests for merge and sort operations
2. Add performance benchmarks
3. Add tests for different label types (not just strings)
4. Add tests for unlabelled nodes mixed with labelled nodes
5. Add friend class accessor to verify internal nodemap structure
6. Test with different allocators
7. Add multi-threaded stress tests (if thread-safety is a goal)

## File Summary

| File | Purpose | Lines |
|------|---------|-------|
| test_data.h | StringData class definition | ~70 |
| string_labeller.h | SubtreeLabeller implementation | ~40 |
| test_utils.h | Verification utilities | ~200 |
| tree_tests.cpp | Unit tests (28 tests) | ~850 |
| random_tree_test.cpp | Random stress testing | ~450 |
| Makefile | Build system | ~80 |
| TESTING.md | This file | ~400 |

**Total test framework: ~2090 lines of testing code**
