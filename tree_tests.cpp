#include "tree.hh"
#include "test_data.h"
#include "string_labeller.h"
#include "test_utils.h"
#include <iostream>
#include <cassert>
#include <sstream>
#include <random>
#include <vector>
#include <algorithm>

// Test result tracking
struct TestResult {
    std::string test_name;
    bool passed;
    std::string error_message;
};

std::vector<TestResult> test_results;

// Macro for test assertions
#define ASSERT_TRUE(condition, message) \
    do { \
        if (!(condition)) { \
            std::ostringstream oss; \
            oss << "Assertion failed at line " << __LINE__ << ": " << message; \
            throw std::runtime_error(oss.str()); \
        } \
    } while(0)

#define VERIFY_MAP(tree) \
    do { \
        std::string error_msg; \
        bool ok = MapVerifier::verify_all(tree, error_msg); \
        ASSERT_TRUE(ok, "Map verification failed: " + error_msg); \
    } while(0)

// Random string generator
class RandomStringGenerator {
    std::vector<std::string> word_pool;
    std::mt19937 gen;
    std::uniform_int_distribution<> dis;

public:
    RandomStringGenerator(unsigned seed = 42) : gen(seed) {
        // Create a pool of words with repetition
        word_pool = {
            "apple", "banana", "cherry", "date", "elderberry",
            "fig", "grape", "honeydew", "kiwi", "lemon",
            "mango", "nectarine", "orange", "papaya", "quince",
            "apple", "banana", "cherry",  // Repeats for testing
            "grape", "lemon", "mango"
        };
        dis = std::uniform_int_distribution<>(0, word_pool.size() - 1);
    }

    std::string get() {
        return word_pool[dis(gen)];
    }

    std::string get_unique(int id) {
        return word_pool[id % word_pool.size()] + "_" + std::to_string(id);
    }
};

// Test runner
void run_test(const std::string& name, void (*test_func)()) {
    std::cout << "Running test: " << name << "... ";
    TestResult result;
    result.test_name = name;
    try {
        test_func();
        result.passed = true;
        result.error_message = "";
        std::cout << "PASSED" << std::endl;
    } catch (const std::exception& e) {
        result.passed = false;
        result.error_message = e.what();
        std::cout << "FAILED" << std::endl;
        std::cout << "  Error: " << e.what() << std::endl;
    } catch (...) {
        result.passed = false;
        result.error_message = "Unknown exception";
        std::cout << "FAILED (unknown exception)" << std::endl;
    }
    test_results.push_back(result);
}

// =============================================================================
// INSERTION TESTS
// =============================================================================

void test_set_head() {
    tree<StringData> tr;
    StringLabeller labeller;
    tr.map_on(&labeller);

    tr.set_head(StringData("root"));
    VERIFY_MAP(tr);

    ASSERT_TRUE(tr.size() == 1, "Tree should have 1 node");
    ASSERT_TRUE(tr.begin()->value() == "root", "Root value incorrect");
}

void test_append_child() {
    tree<StringData> tr;
    StringLabeller labeller;
    tr.map_on(&labeller);

    auto root = tr.set_head(StringData("root"));
    VERIFY_MAP(tr);

    tr.append_child(root, StringData("child1"));
    VERIFY_MAP(tr);

    tr.append_child(root, StringData("child2"));
    VERIFY_MAP(tr);

    ASSERT_TRUE(tr.size() == 3, "Tree should have 3 nodes");
    ASSERT_TRUE(tr.number_of_children(root) == 2, "Root should have 2 children");
}

void test_prepend_child() {
    tree<StringData> tr;
    StringLabeller labeller;
    tr.map_on(&labeller);

    auto root = tr.set_head(StringData("root"));
    tr.prepend_child(root, StringData("first"));
    VERIFY_MAP(tr);

    tr.prepend_child(root, StringData("second"));
    VERIFY_MAP(tr);

    ASSERT_TRUE(tr.size() == 3, "Tree should have 3 nodes");

    auto first_child = tr.begin(root);
    ASSERT_TRUE(first_child->value() == "second", "First child should be 'second'");
}

void test_insert_sibling() {
    tree<StringData> tr;
    StringLabeller labeller;
    tr.map_on(&labeller);

    auto root = tr.set_head(StringData("root"));
    auto child1 = tr.append_child(root, StringData("child1"));
    VERIFY_MAP(tr);

    tr.insert(child1, StringData("inserted"));
    VERIFY_MAP(tr);

    ASSERT_TRUE(tr.size() == 3, "Tree should have 3 nodes");
}

void test_insert_after() {
    tree<StringData> tr;
    StringLabeller labeller;
    tr.map_on(&labeller);

    auto root = tr.set_head(StringData("root"));
    auto child1 = tr.append_child(root, StringData("child1"));
    VERIFY_MAP(tr);

    tr.insert_after(child1, StringData("after"));
    VERIFY_MAP(tr);

    ASSERT_TRUE(tr.size() == 3, "Tree should have 3 nodes");
    ASSERT_TRUE(tr.number_of_children(root) == 2, "Root should have 2 children");
}

void test_insert_subtree() {
    tree<StringData> tr;
    StringLabeller labeller;
    tr.map_on(&labeller);

    auto root = tr.set_head(StringData("root"));
    auto child1 = tr.append_child(root, StringData("child1"));
    VERIFY_MAP(tr);

    // Create subtree to insert
    tree<StringData> subtree;
    subtree.set_head(StringData("subtree_root"));
    auto sr = subtree.begin();
    subtree.append_child(sr, StringData("subtree_child"));

    // Insert subtree before child1
    tr.insert_subtree(child1, subtree.begin());
    VERIFY_MAP(tr);

    ASSERT_TRUE(tr.size() == 4, "Tree should have 4 nodes");
}

// =============================================================================
// DELETION TESTS
// =============================================================================

void test_erase_node() {
    tree<StringData> tr;
    StringLabeller labeller;
    tr.map_on(&labeller);

    auto root = tr.set_head(StringData("root"));
    auto child1 = tr.append_child(root, StringData("child1"));
    auto child2 = tr.append_child(root, StringData("child2"));
    VERIFY_MAP(tr);

    tr.erase(child1);
    VERIFY_MAP(tr);

    ASSERT_TRUE(tr.size() == 2, "Tree should have 2 nodes after erase");
    ASSERT_TRUE(tr.number_of_children(root) == 1, "Root should have 1 child");
}

void test_erase_children() {
    tree<StringData> tr;
    StringLabeller labeller;
    tr.map_on(&labeller);

    auto root = tr.set_head(StringData("root"));
    tr.append_child(root, StringData("child1"));
    tr.append_child(root, StringData("child2"));
    tr.append_child(root, StringData("child3"));
    VERIFY_MAP(tr);

    tr.erase_children(root);
    VERIFY_MAP(tr);

    ASSERT_TRUE(tr.size() == 1, "Tree should have 1 node");
    ASSERT_TRUE(tr.number_of_children(root) == 0, "Root should have no children");
}

void test_erase_subtree() {
    tree<StringData> tr;
    StringLabeller labeller;
    tr.map_on(&labeller);

    auto root = tr.set_head(StringData("root"));
    auto child1 = tr.append_child(root, StringData("child1"));
    tr.append_child(child1, StringData("grandchild1"));
    tr.append_child(child1, StringData("grandchild2"));
    auto child2 = tr.append_child(root, StringData("child2"));
    VERIFY_MAP(tr);

    ASSERT_TRUE(tr.size() == 5, "Tree should have 5 nodes");

    tr.erase(child1);
    VERIFY_MAP(tr);

    ASSERT_TRUE(tr.size() == 2, "Tree should have 2 nodes after subtree erase");
}

// =============================================================================
// MOVE AND REPARENT TESTS
// =============================================================================

void test_move_after() {
    tree<StringData> tr;
    StringLabeller labeller;
    tr.map_on(&labeller);

    auto root = tr.set_head(StringData("root"));
    auto child1 = tr.append_child(root, StringData("child1"));
    auto child2 = tr.append_child(root, StringData("child2"));
    auto child3 = tr.append_child(root, StringData("child3"));
    VERIFY_MAP(tr);

    tr.move_after(child1, child3);
    VERIFY_MAP(tr);

    ASSERT_TRUE(tr.size() == 4, "Tree size should remain 4");

    // Verify order: child1, child3, child2
    auto it = tr.begin(root);
    ASSERT_TRUE(it->value() == "child1", "First child should be child1");
    ++it;
    ASSERT_TRUE(it->value() == "child3", "Second child should be child3");
}

void test_move_before() {
    tree<StringData> tr;
    StringLabeller labeller;
    tr.map_on(&labeller);

    auto root = tr.set_head(StringData("root"));
    auto child1 = tr.append_child(root, StringData("child1"));
    auto child2 = tr.append_child(root, StringData("child2"));
    auto child3 = tr.append_child(root, StringData("child3"));
    VERIFY_MAP(tr);

    tr.move_before(child1, child3);
    VERIFY_MAP(tr);

    ASSERT_TRUE(tr.size() == 4, "Tree size should remain 4");

    // Verify order: child3, child1, child2
    auto it = tr.begin(root);
    ASSERT_TRUE(it->value() == "child3", "First child should be child3");
}

void test_reparent() {
    tree<StringData> tr;
    StringLabeller labeller;
    tr.map_on(&labeller);

    auto root = tr.set_head(StringData("root"));
    auto child1 = tr.append_child(root, StringData("child1"));
    auto child2 = tr.append_child(root, StringData("child2"));
    auto grandchild1 = tr.append_child(child1, StringData("grandchild1"));
    VERIFY_MAP(tr);

    // Move grandchild1 to be child of child2
    tree<StringData>::sibling_iterator begin = grandchild1;
    tree<StringData>::sibling_iterator end = grandchild1;
    ++end;

    tr.reparent(child2, begin, end);
    VERIFY_MAP(tr);

    ASSERT_TRUE(tr.size() == 4, "Tree size should remain 4");
    ASSERT_TRUE(tr.number_of_children(child1) == 0, "child1 should have no children");
    ASSERT_TRUE(tr.number_of_children(child2) == 1, "child2 should have 1 child");
}

void test_flatten() {
    tree<StringData> tr;
    StringLabeller labeller;
    tr.map_on(&labeller);

    auto root = tr.set_head(StringData("root"));
    auto child1 = tr.append_child(root, StringData("child1"));
    tr.append_child(child1, StringData("grandchild1"));
    tr.append_child(child1, StringData("grandchild2"));
    VERIFY_MAP(tr);

    ASSERT_TRUE(tr.number_of_children(child1) == 2, "child1 should have 2 children");

    tr.flatten(child1);
    VERIFY_MAP(tr);

    ASSERT_TRUE(tr.number_of_children(child1) == 0, "child1 should have no children after flatten");
    ASSERT_TRUE(tr.number_of_children(root) == 3, "root should have 3 children after flatten");
}

void test_wrap() {
    tree<StringData> tr;
    StringLabeller labeller;
    tr.map_on(&labeller);

    auto root = tr.set_head(StringData("root"));
    auto child1 = tr.append_child(root, StringData("child1"));
    VERIFY_MAP(tr);

    tr.wrap(child1, StringData("wrapper"));
    VERIFY_MAP(tr);

    ASSERT_TRUE(tr.size() == 3, "Tree should have 3 nodes");
    ASSERT_TRUE(tr.number_of_children(root) == 1, "root should have 1 child");

    auto wrapper = tr.begin(root);
    ASSERT_TRUE(wrapper->value() == "wrapper", "Wrapper node should exist");
    ASSERT_TRUE(tr.number_of_children(wrapper) == 1, "Wrapper should have 1 child");
}

// =============================================================================
// COPY TESTS
// =============================================================================

void test_copy_constructor() {
    tree<StringData> tr;
    StringLabeller labeller;
    tr.map_on(&labeller);

    auto root = tr.set_head(StringData("root"));
    tr.append_child(root, StringData("child1"));
    tr.append_child(root, StringData("child2"));
    VERIFY_MAP(tr);

    // Copy the tree
    tree<StringData> tr_copy(tr);
    tr_copy.map_on(&labeller);
    VERIFY_MAP(tr_copy);

    ASSERT_TRUE(tr_copy.size() == tr.size(), "Copied tree should have same size");
    ASSERT_TRUE(tr_copy.begin()->value() == "root", "Copied tree should have correct root");
}

void test_assignment() {
    tree<StringData> tr;
    StringLabeller labeller;
    tr.map_on(&labeller);

    auto root = tr.set_head(StringData("root"));
    tr.append_child(root, StringData("child1"));
    VERIFY_MAP(tr);

    tree<StringData> tr2;
    tr2 = tr;
    tr2.map_on(&labeller);
    VERIFY_MAP(tr2);

    ASSERT_TRUE(tr2.size() == tr.size(), "Assigned tree should have same size");
}

void test_subtree_copy() {
    tree<StringData> tr;
    StringLabeller labeller;
    tr.map_on(&labeller);

    auto root = tr.set_head(StringData("root"));
    auto child1 = tr.append_child(root, StringData("child1"));
    tr.append_child(child1, StringData("grandchild1"));
    tr.append_child(root, StringData("child2"));
    VERIFY_MAP(tr);

    // Extract subtree
    tree<StringData>::sibling_iterator begin = child1;
    tree<StringData>::sibling_iterator end = child1;
    ++end;

    tree<StringData> sub = tr.subtree(begin, end);
    sub.map_on(&labeller);
    VERIFY_MAP(sub);

    ASSERT_TRUE(sub.size() == 2, "Subtree should have 2 nodes");
    ASSERT_TRUE(sub.begin()->value() == "child1", "Subtree root should be child1");
}

// =============================================================================
// SWAP TESTS
// =============================================================================

void test_swap_siblings() {
    tree<StringData> tr;
    StringLabeller labeller;
    tr.map_on(&labeller);

    auto root = tr.set_head(StringData("root"));
    auto child1 = tr.append_child(root, StringData("child1"));
    auto child2 = tr.append_child(root, StringData("child2"));
    VERIFY_MAP(tr);

    tr.swap(tree<StringData>::sibling_iterator(child1));
    VERIFY_MAP(tr);

    // Verify swap occurred
    auto first = tr.begin(root);
    ASSERT_TRUE(first->value() == "child2", "First child should now be child2");
}

void test_swap_nodes() {
    tree<StringData> tr;
    StringLabeller labeller;
    tr.map_on(&labeller);

    auto root = tr.set_head(StringData("root"));
    auto child1 = tr.append_child(root, StringData("child1"));
    auto child2 = tr.append_child(root, StringData("child2"));
    tr.append_child(child1, StringData("grandchild1"));
    VERIFY_MAP(tr);

    tr.swap(child1, child2);
    VERIFY_MAP(tr);

    // After swap, grandchild1 should still be under what was child1
    ASSERT_TRUE(tr.number_of_children(child1) == 1, "Swapped node should keep children");
}

// =============================================================================
// REPLACE TESTS
// =============================================================================

void test_replace_node() {
    tree<StringData> tr;
    StringLabeller labeller;
    tr.map_on(&labeller);

    auto root = tr.set_head(StringData("root"));
    auto child1 = tr.append_child(root, StringData("child1"));
    tr.append_child(child1, StringData("grandchild1"));
    VERIFY_MAP(tr);

    tr.replace(child1, StringData("replaced"));
    VERIFY_MAP(tr);

    ASSERT_TRUE(tr.size() == 3, "Tree size should remain 3");

    auto first_child = tr.begin(root);
    ASSERT_TRUE(first_child->value() == "replaced", "Node should be replaced");
    ASSERT_TRUE(tr.number_of_children(first_child) == 1, "Replaced node should keep children");
}

// =============================================================================
// MOVE OUT/IN TESTS
// =============================================================================

void test_move_out_in() {
    tree<StringData> tr;
    StringLabeller labeller;
    tr.map_on(&labeller);

    auto root = tr.set_head(StringData("root"));
    auto child1 = tr.append_child(root, StringData("child1"));
    tr.append_child(child1, StringData("grandchild1"));
    auto child2 = tr.append_child(root, StringData("child2"));
    auto child3 = tr.append_child(root, StringData("child3"));
    VERIFY_MAP(tr);

    // Move out child1 subtree
    tree<StringData> subtree = tr.move_out(child1);
    VERIFY_MAP(tr);

    subtree.map_on(&labeller);
    VERIFY_MAP(subtree);

    ASSERT_TRUE(tr.size() == 3, "Original tree should have 3 nodes");
    ASSERT_TRUE(subtree.size() == 2, "Moved subtree should have 2 nodes");

    // Move it back in before child3 (child3 now has a previous sibling: child2)
    tr.move_in(child3, subtree);
    VERIFY_MAP(tr);

    ASSERT_TRUE(tr.size() == 5, "Tree should have 5 nodes after move_in");
    ASSERT_TRUE(subtree.empty(), "Source tree should be empty after move_in");
}

void test_move_in_below() {
    tree<StringData> tr;
    StringLabeller labeller;
    tr.map_on(&labeller);

    auto root = tr.set_head(StringData("root"));
    auto child1 = tr.append_child(root, StringData("child1"));
    VERIFY_MAP(tr);

    tree<StringData> subtree;
    subtree.set_head(StringData("subtree_root"));
    subtree.append_child(subtree.begin(), StringData("subtree_child"));

    // Need to map the subtree before moving it into a mapped tree
    subtree.map_on(&labeller);

    tr.move_in_below(child1, subtree);
    VERIFY_MAP(tr);

    ASSERT_TRUE(tr.size() == 4, "Tree should have 4 nodes");
    // move_in_below moves the entire subtree including its root as children
    // So child1 has 1 child (subtree_root), which has 1 child (subtree_child)
    ASSERT_TRUE(tr.number_of_children(child1) == 1, "child1 should have 1 child");

    // Verify the structure: child1 -> subtree_root -> subtree_child
    auto subtree_root = tr.begin(child1);
    ASSERT_TRUE(subtree_root->value() == "subtree_root", "First child should be subtree_root");
    ASSERT_TRUE(tr.number_of_children(subtree_root) == 1, "subtree_root should have 1 child");
}

// =============================================================================
// COMPLEX SCENARIO TESTS
// =============================================================================

void test_complex_operations_sequence() {
    tree<StringData> tr;
    StringLabeller labeller;
    tr.map_on(&labeller);

    // Build a complex tree
    auto root = tr.set_head(StringData("root"));
    VERIFY_MAP(tr);

    auto a = tr.append_child(root, StringData("A"));
    VERIFY_MAP(tr);

    auto b = tr.append_child(root, StringData("B"));
    VERIFY_MAP(tr);

    auto a1 = tr.append_child(a, StringData("A1"));
    VERIFY_MAP(tr);

    auto a2 = tr.append_child(a, StringData("A2"));
    VERIFY_MAP(tr);

    tr.append_child(a1, StringData("A1a"));
    VERIFY_MAP(tr);

    tr.append_child(b, StringData("B1"));
    VERIFY_MAP(tr);

    // Perform various operations
    tr.move_after(a1, a2);
    VERIFY_MAP(tr);

    auto c = tr.insert_after(b, StringData("C"));
    VERIFY_MAP(tr);

    tr.append_child(c, StringData("C1"));
    VERIFY_MAP(tr);

    tree<StringData>::sibling_iterator begin = a1;
    tree<StringData>::sibling_iterator end = a1;
    ++end;
    tr.reparent(c, begin, end);
    VERIFY_MAP(tr);

    // Final verification
    // Count: root, A, B, A1, A2, A1a, B1, C, C1 = 9 nodes
    // A1 and A1a are moved to C, not copied, so total is still 9
    ASSERT_TRUE(tr.size() == 9, "Tree should have 9 nodes");
    VERIFY_MAP(tr);
}

void test_repeated_labels() {
    tree<StringData> tr;
    StringLabeller labeller;
    tr.map_on(&labeller);

    auto root = tr.set_head(StringData("apple"));
    VERIFY_MAP(tr);

    tr.append_child(root, StringData("apple"));
    VERIFY_MAP(tr);

    tr.append_child(root, StringData("banana"));
    VERIFY_MAP(tr);

    tr.append_child(root, StringData("apple"));
    VERIFY_MAP(tr);

    ASSERT_TRUE(tr.size() == 4, "Tree should have 4 nodes");

    // Count nodes with "apple" label
    int apple_count = 0;
    for (auto it = tr.begin(); it != tr.end(); ++it) {
        if (it->value() == "apple") {
            apple_count++;
        }
    }
    ASSERT_TRUE(apple_count == 3, "Should have 3 nodes with 'apple' label");

    VERIFY_MAP(tr);
}

// =============================================================================
// MAIN TEST RUNNER
// =============================================================================

int main() {
    std::cout << "========================================" << std::endl;
    std::cout << "Labelled Tree Test Suite" << std::endl;
    std::cout << "========================================" << std::endl << std::endl;

    // Insertion tests
    std::cout << "=== INSERTION TESTS ===" << std::endl;
    run_test("set_head", test_set_head);
    run_test("append_child", test_append_child);
    run_test("prepend_child", test_prepend_child);
    run_test("insert_sibling", test_insert_sibling);
    run_test("insert_after", test_insert_after);
    run_test("insert_subtree", test_insert_subtree);

    // Deletion tests
    std::cout << "\n=== DELETION TESTS ===" << std::endl;
    run_test("erase_node", test_erase_node);
    run_test("erase_children", test_erase_children);
    run_test("erase_subtree", test_erase_subtree);

    // Move and reparent tests
    std::cout << "\n=== MOVE AND REPARENT TESTS ===" << std::endl;
    run_test("move_after", test_move_after);
    run_test("move_before", test_move_before);
    run_test("reparent", test_reparent);
    run_test("flatten", test_flatten);
    run_test("wrap", test_wrap);

    // Copy tests
    std::cout << "\n=== COPY TESTS ===" << std::endl;
    run_test("copy_constructor", test_copy_constructor);
    run_test("assignment", test_assignment);
    run_test("subtree_copy", test_subtree_copy);

    // Swap tests
    std::cout << "\n=== SWAP TESTS ===" << std::endl;
    run_test("swap_siblings", test_swap_siblings);
    run_test("swap_nodes", test_swap_nodes);

    // Replace tests
    std::cout << "\n=== REPLACE TESTS ===" << std::endl;
    run_test("replace_node", test_replace_node);

    // Move out/in tests
    std::cout << "\n=== MOVE OUT/IN TESTS ===" << std::endl;
    run_test("move_out_in", test_move_out_in);
    run_test("move_in_below", test_move_in_below);

    // Complex scenario tests
    std::cout << "\n=== COMPLEX SCENARIO TESTS ===" << std::endl;
    run_test("complex_operations_sequence", test_complex_operations_sequence);
    run_test("repeated_labels", test_repeated_labels);

    // Print summary
    std::cout << "\n========================================" << std::endl;
    std::cout << "TEST SUMMARY" << std::endl;
    std::cout << "========================================" << std::endl;

    int passed = 0;
    int failed = 0;
    for (const auto& result : test_results) {
        if (result.passed) {
            passed++;
        } else {
            failed++;
            std::cout << "FAILED: " << result.test_name << std::endl;
            std::cout << "  " << result.error_message << std::endl;
        }
    }

    std::cout << "\nTotal tests: " << test_results.size() << std::endl;
    std::cout << "Passed: " << passed << std::endl;
    std::cout << "Failed: " << failed << std::endl;

    return failed == 0 ? 0 : 1;
}
