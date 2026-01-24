#include "tree.hh"
#include "string_labeller.h"
#include "test_utils.h"
#include <iostream>
#include <string>
#include <functional>

// ===== ERASE OPERATIONS TESTS (PART 0) =====

// Test erase single node
void test_erase_single() {
    std::cout << "\n=== Testing erase (single node) ===" << std::endl;
    StringLabeller labeller;

    tree<std::string, StringLabel> tr;
    tr.map_on(&labeller);
    auto root = tr.set_head("root");
    tr.append_child(root, "child1");
    auto child2 = tr.append_child(root, "child2");
    tr.append_child(root, "child3");

    std::cout << "Before erase:" << std::endl;
    TreeTest::print_tree(tr);

    auto next = tr.erase(child2);

    std::cout << "After erasing child2:" << std::endl;
    TreeTest::print_tree(tr);
    std::cout << "Returned iterator points to: " << *next << std::endl;
    tr.debug_verify_consistency();
}

// Test erase node with subtree
void test_erase_subtree() {
    std::cout << "\n=== Testing erase (node with subtree) ===" << std::endl;
    StringLabeller labeller;

    tree<std::string, StringLabel> tr;
    tr.map_on(&labeller);
    auto root = tr.set_head("root");
    tr.append_child(root, "child1");
    auto child2 = tr.append_child(root, "child2");
    tr.append_child(child2, "grandchild2a");
    tr.append_child(child2, "grandchild2b");
    tr.append_child(root, "child3");

    std::cout << "Before erase:" << std::endl;
    TreeTest::print_tree(tr);

    tr.erase(child2);

    std::cout << "After erasing child2 (and its entire subtree):" << std::endl;
    TreeTest::print_tree(tr);
    tr.debug_verify_consistency();
}

// Test erase_children
void test_erase_children() {
    std::cout << "\n=== Testing erase_children ===" << std::endl;
    StringLabeller labeller;

    tree<std::string, StringLabel> tr;
    tr.map_on(&labeller);
    auto root = tr.set_head("root");
    auto parent = tr.append_child(root, "parent");
    tr.append_child(parent, "child1");
    auto child2 = tr.append_child(parent, "child2");
    tr.append_child(child2, "grandchild");
    tr.append_child(parent, "child3");
    tr.append_child(root, "sibling");

    std::cout << "Before erase_children:" << std::endl;
    TreeTest::print_tree(tr);

    tr.erase_children(parent);

    std::cout << "After erase_children(parent) - parent remains but has no children:" << std::endl;
    TreeTest::print_tree(tr);
    tr.debug_verify_consistency();
}

// Test erase_children on node with no children
void test_erase_children_empty() {
    std::cout << "\n=== Testing erase_children (no children) ===" << std::endl;
    StringLabeller labeller;

    tree<std::string, StringLabel> tr;
    tr.map_on(&labeller);
    auto root = tr.set_head("root");
    auto leaf = tr.append_child(root, "leaf");

    std::cout << "Before erase_children on leaf:" << std::endl;
    TreeTest::print_tree(tr);

    tr.erase_children(leaf);

    std::cout << "After erase_children(leaf) - should be unchanged:" << std::endl;
    TreeTest::print_tree(tr);
    tr.debug_verify_consistency();
}

// Test erase_right_siblings
void test_erase_right_siblings() {
    std::cout << "\n=== Testing erase_right_siblings ===" << std::endl;
    StringLabeller labeller;

    tree<std::string, StringLabel> tr;
    tr.map_on(&labeller);
    auto root = tr.set_head("root");
    tr.append_child(root, "child1");
    auto child2 = tr.append_child(root, "child2");
    auto child3 = tr.append_child(root, "child3");
    tr.append_child(child3, "grandchild3");
    tr.append_child(root, "child4");
    tr.append_child(root, "child5");

    std::cout << "Before erase_right_siblings:" << std::endl;
    TreeTest::print_tree(tr);

    tr.erase_right_siblings(child2);

    std::cout << "After erase_right_siblings(child2) - child3, child4, child5 removed:" << std::endl;
    TreeTest::print_tree(tr);
    tr.debug_verify_consistency();
}

// Test erase_left_siblings
void test_erase_left_siblings() {
    std::cout << "\n=== Testing erase_left_siblings ===" << std::endl;
    StringLabeller labeller;

    tree<std::string, StringLabel> tr;
    tr.map_on(&labeller);
    auto root = tr.set_head("root");
    auto child1 = tr.append_child(root, "child1");
    tr.append_child(child1, "grandchild1");
    tr.append_child(root, "child2");
    tr.append_child(root, "child3");
    auto child4 = tr.append_child(root, "child4");
    tr.append_child(root, "child5");

    std::cout << "Before erase_left_siblings:" << std::endl;
    TreeTest::print_tree(tr);

    tr.erase_left_siblings(child4);

    std::cout << "After erase_left_siblings(child4) - child1, child2, child3 removed:" << std::endl;
    TreeTest::print_tree(tr);
    tr.debug_verify_consistency();
}

// Test erase_right_siblings when no right siblings
void test_erase_right_siblings_none() {
    std::cout << "\n=== Testing erase_right_siblings (no right siblings) ===" << std::endl;
    StringLabeller labeller;

    tree<std::string, StringLabel> tr;
    tr.map_on(&labeller);
    auto root = tr.set_head("root");
    tr.append_child(root, "child1");
    tr.append_child(root, "child2");
    auto child3 = tr.append_child(root, "child3");

    std::cout << "Before erase_right_siblings on last child:" << std::endl;
    TreeTest::print_tree(tr);

    tr.erase_right_siblings(child3);

    std::cout << "After erase_right_siblings(child3) - should be unchanged:" << std::endl;
    TreeTest::print_tree(tr);
    tr.debug_verify_consistency();
}

// Test erase_left_siblings when no left siblings
void test_erase_left_siblings_none() {
    std::cout << "\n=== Testing erase_left_siblings (no left siblings) ===" << std::endl;
    StringLabeller labeller;

    tree<std::string, StringLabel> tr;
    tr.map_on(&labeller);
    auto root = tr.set_head("root");
    auto child1 = tr.append_child(root, "child1");
    tr.append_child(root, "child2");
    tr.append_child(root, "child3");

    std::cout << "Before erase_left_siblings on first child:" << std::endl;
    TreeTest::print_tree(tr);

    tr.erase_left_siblings(child1);

    std::cout << "After erase_left_siblings(child1) - should be unchanged:" << std::endl;
    TreeTest::print_tree(tr);
    tr.debug_verify_consistency();
}

// Test append_child with empty node
void test_append_child_empty() {
    std::cout << "\n=== Testing append_child (empty node) ===" << std::endl;
    StringLabeller labeller;

    tree<std::string, StringLabel> tr;
    tr.map_on(&labeller);
    auto root = tr.set_head("root");
    tr.append_child(root, "child1");

    std::cout << "Before append_child (empty):" << std::endl;
    TreeTest::print_tree(tr);

    auto empty = tr.append_child(root);
    std::cout << "After append_child (empty):" << std::endl;
    TreeTest::print_tree(tr);
    tr.debug_verify_consistency();

    // Verify the empty node is there
    std::cout << "Empty node value: '" << *empty << "'" << std::endl;
}

// Test prepend_child with empty node
void test_prepend_child_empty() {
    std::cout << "\n=== Testing prepend_child (empty node) ===" << std::endl;
    StringLabeller labeller;

    tree<std::string, StringLabel> tr;
    tr.map_on(&labeller);
    auto root = tr.set_head("root");
    tr.append_child(root, "child1");
    tr.append_child(root, "child2");

    std::cout << "Before prepend_child (empty):" << std::endl;
    TreeTest::print_tree(tr);

    auto empty = tr.prepend_child(root);
    std::cout << "After prepend_child (empty) - should be first child:" << std::endl;
    TreeTest::print_tree(tr);
    tr.debug_verify_consistency();
}

// Test append_child with const T& value
void test_append_child_value() {
    std::cout << "\n=== Testing append_child (const T&) ===" << std::endl;
    StringLabeller labeller;

    tree<std::string, StringLabel> tr;
    tr.map_on(&labeller);
    auto root = tr.set_head("root");

    std::string value = "child1";
    tr.append_child(root, value);
    tr.append_child(root, "child2");

    std::cout << "After appending children:" << std::endl;
    TreeTest::print_tree(tr);
    tr.debug_verify_consistency();
}

// Test append_child with T&& value (move semantics)
void test_append_child_move() {
    std::cout << "\n=== Testing append_child (T&&) ===" << std::endl;
    StringLabeller labeller;

    tree<std::string, StringLabel> tr;
    tr.map_on(&labeller);
    auto root = tr.set_head("root");

    std::string value = "moved_child";
    tr.append_child(root, std::move(value));

    std::cout << "After append_child with move:" << std::endl;
    TreeTest::print_tree(tr);
    std::cout << "Original string after move: '" << value << "'" << std::endl;
    tr.debug_verify_consistency();
}

// Test prepend_child with const T& value
void test_prepend_child_value() {
    std::cout << "\n=== Testing prepend_child (const T&) ===" << std::endl;
    StringLabeller labeller;

    tree<std::string, StringLabel> tr;
    tr.map_on(&labeller);
    auto root = tr.set_head("root");

    tr.append_child(root, "child1");
    tr.append_child(root, "child2");

    std::cout << "Before prepend:" << std::endl;
    TreeTest::print_tree(tr);

    std::string value = "first_child";
    tr.prepend_child(root, value);

    std::cout << "After prepend_child (should be first):" << std::endl;
    TreeTest::print_tree(tr);
    tr.debug_verify_consistency();
}

// Test prepend_child with T&& value (move semantics)
void test_prepend_child_move() {
    std::cout << "\n=== Testing prepend_child (T&&) ===" << std::endl;
    StringLabeller labeller;

    tree<std::string, StringLabel> tr;
    tr.map_on(&labeller);
    auto root = tr.set_head("root");

    tr.append_child(root, "child1");

    std::string value = "moved_first";
    tr.prepend_child(root, std::move(value));

    std::cout << "After prepend_child with move:" << std::endl;
    TreeTest::print_tree(tr);
    tr.debug_verify_consistency();
}

// Test append_child with iterator (copying subtree)
void test_append_child_subtree() {
    std::cout << "\n=== Testing append_child (iter - subtree copy) ===" << std::endl;
    StringLabeller labeller;

    tree<std::string, StringLabel> tr1;
    tr1.map_on(&labeller);
    auto root1 = tr1.set_head("tree1_root");
    auto subtree_root = tr1.append_child(root1, "subtree");
    tr1.append_child(subtree_root, "sub_child1");
    tr1.append_child(subtree_root, "sub_child2");

    tree<std::string, StringLabel> tr2;
    tr2.map_on(&labeller);
    auto root2 = tr2.set_head("tree2_root");
    tr2.append_child(root2, "existing_child");

    std::cout << "Tree 1 (source):" << std::endl;
    TreeTest::print_tree(tr1);

    std::cout << "Tree 2 before append:" << std::endl;
    TreeTest::print_tree(tr2);

    tr2.append_child(root2, subtree_root);

    std::cout << "Tree 2 after appending subtree:" << std::endl;
    TreeTest::print_tree(tr2);
    tr2.debug_verify_consistency();

    std::cout << "Tree 1 (should be unchanged):" << std::endl;
    TreeTest::print_tree(tr1);
    tr1.debug_verify_consistency();
}

// Test prepend_child with iterator (copying subtree)
void test_prepend_child_subtree() {
    std::cout << "\n=== Testing prepend_child (iter - subtree copy) ===" << std::endl;
    StringLabeller labeller;

    tree<std::string, StringLabel> tr1;
    tr1.map_on(&labeller);
    auto root1 = tr1.set_head("tree1_root");
    auto subtree_root = tr1.append_child(root1, "subtree");
    tr1.append_child(subtree_root, "sub_child1");
    tr1.append_child(subtree_root, "sub_child2");

    tree<std::string, StringLabel> tr2;
    tr2.map_on(&labeller);
    auto root2 = tr2.set_head("tree2_root");
    tr2.append_child(root2, "existing_child1");
    tr2.append_child(root2, "existing_child2");

    std::cout << "Tree 2 before prepend:" << std::endl;
    TreeTest::print_tree(tr2);

    tr2.prepend_child(root2, subtree_root);

    std::cout << "Tree 2 after prepending subtree (should be first child):" << std::endl;
    TreeTest::print_tree(tr2);
    tr2.debug_verify_consistency();
}

// Test append_children with sibling range
void test_append_children_range() {
    std::cout << "\n=== Testing append_children (sibling range) ===" << std::endl;
    StringLabeller labeller;

    tree<std::string, StringLabel> tr1;
    tr1.map_on(&labeller);
    auto root1 = tr1.set_head("source");
    auto child1 = tr1.append_child(root1, "s_child1");
    tr1.append_child(child1, "s_grandchild1");
    auto child2 = tr1.append_child(root1, "s_child2");
    tr1.append_child(child2, "s_grandchild2");
    auto child3 = tr1.append_child(root1, "s_child3");

    tree<std::string, StringLabel> tr2;
    tr2.map_on(&labeller);
    auto root2 = tr2.set_head("target");
    tr2.append_child(root2, "t_existing");

    std::cout << "Source tree:" << std::endl;
    TreeTest::print_tree(tr1);

    std::cout << "Target tree before append_children:" << std::endl;
    TreeTest::print_tree(tr2);

    // Get sibling iterators for range [child1, child3)
    auto from = tr1.begin(root1);
    auto to = from;
    ++to;
    ++to;  // Now pointing to child3

    tr2.append_children(root2, from, to);

    std::cout << "Target tree after append_children (child1 and child2 with their subtrees):" << std::endl;
    TreeTest::print_tree(tr2);
    tr2.debug_verify_consistency();
}

// Test prepend_children with sibling range
void test_prepend_children_range() {
    std::cout << "\n=== Testing prepend_children (sibling range) ===" << std::endl;
    StringLabeller labeller;

    tree<std::string, StringLabel> tr1;
    tr1.map_on(&labeller);
    auto root1 = tr1.set_head("source");
    auto child1 = tr1.append_child(root1, "s_child1");
    tr1.append_child(child1, "s_grandchild1");
    auto child2 = tr1.append_child(root1, "s_child2");
    auto child3 = tr1.append_child(root1, "s_child3");

    tree<std::string, StringLabel> tr2;
    tr2.map_on(&labeller);
    auto root2 = tr2.set_head("target");
    tr2.append_child(root2, "t_existing1");
    tr2.append_child(root2, "t_existing2");

    std::cout << "Target tree before prepend_children:" << std::endl;
    TreeTest::print_tree(tr2);

    // Get sibling iterators for range [child1, child3)
    auto from = tr1.begin(root1);
    auto to = from;
    ++to;
    ++to;  // Now pointing to child3

    tr2.prepend_children(root2, from, to);

    std::cout << "Target tree after prepend_children (should be first children):" << std::endl;
    TreeTest::print_tree(tr2);
    tr2.debug_verify_consistency();
}

// Test mixed operations
void test_mixed_operations() {
    std::cout << "\n=== Testing mixed append/prepend operations ===" << std::endl;
    StringLabeller labeller;

    tree<std::string, StringLabel> tr;
    tr.map_on(&labeller);
    auto root = tr.set_head("root");

    tr.append_child(root, "a");
    tr.prepend_child(root, "b");
    tr.append_child(root, "c");
    tr.prepend_child(root, "d");

    std::cout << "After mixed operations (expected order: d, b, a, c):" << std::endl;
    TreeTest::print_tree(tr);
    tr.debug_verify_consistency();
}

// ===== NEW TESTS FOR INSERT/REPLACE/REPARENT/WRAP =====

// Test set_head with const T&
void test_set_head_value() {
    std::cout << "\n=== Testing set_head (const T&) ===" << std::endl;
    StringLabeller labeller;

    tree<std::string, StringLabel> tr;
    tr.map_on(&labeller);

    std::string value = "my_head";
    auto head = tr.set_head(value);

    std::cout << "After set_head:" << std::endl;
    TreeTest::print_tree(tr);
    std::cout << "Original value: '" << value << "'" << std::endl;
    tr.debug_verify_consistency();
}

// Test set_head with T&&
void test_set_head_move() {
    std::cout << "\n=== Testing set_head (T&&) ===" << std::endl;
    StringLabeller labeller;

    tree<std::string, StringLabel> tr;
    tr.map_on(&labeller);

    std::string value = "moved_head";
    auto head = tr.set_head(std::move(value));

    std::cout << "After set_head with move:" << std::endl;
    TreeTest::print_tree(tr);
    std::cout << "Original value after move: '" << value << "'" << std::endl;
    tr.debug_verify_consistency();
}

// Test insert (as previous sibling) with const T&
void test_insert_sibling_value() {
    std::cout << "\n=== Testing insert (previous sibling, const T&) ===" << std::endl;
    StringLabeller labeller;

    tree<std::string, StringLabel> tr;
    tr.map_on(&labeller);
    auto root = tr.set_head("root");
    auto child1 = tr.append_child(root, "child1");
    auto child2 = tr.append_child(root, "child2");
    auto child3 = tr.append_child(root, "child3");

    std::cout << "Before insert:" << std::endl;
    TreeTest::print_tree(tr);

    std::string value = "inserted";
    tr.insert(child2, value);

    std::cout << "After inserting before child2:" << std::endl;
    TreeTest::print_tree(tr);
    tr.debug_verify_consistency();
}

// Test insert with T&&
void test_insert_sibling_move() {
    std::cout << "\n=== Testing insert (previous sibling, T&&) ===" << std::endl;
    StringLabeller labeller;

    tree<std::string, StringLabel> tr;
    tr.map_on(&labeller);
    auto root = tr.set_head("root");
    tr.append_child(root, "child1");
    auto child2 = tr.append_child(root, "child2");

    std::cout << "Before insert:" << std::endl;
    TreeTest::print_tree(tr);

    std::string value = "moved_insert";
    tr.insert(child2, std::move(value));

    std::cout << "After insert with move:" << std::endl;
    TreeTest::print_tree(tr);
    tr.debug_verify_consistency();
}

// Test insert with sibling_iterator specialization
void test_insert_sibling_iterator() {
    std::cout << "\n=== Testing insert (sibling_iterator specialization) ===" << std::endl;
    StringLabeller labeller;

    tree<std::string, StringLabel> tr;
    tr.map_on(&labeller);
    auto root = tr.set_head("root");
    tr.append_child(root, "child1");
    auto child2 = tr.append_child(root, "child2");
    tr.append_child(root, "child3");

    std::cout << "Before insert:" << std::endl;
    TreeTest::print_tree(tr);

    auto sib_it = tr.begin(root);
    ++sib_it; // Point to child2

    tr.insert(sib_it, "before_child2");

    std::cout << "After insert using sibling_iterator:" << std::endl;
    TreeTest::print_tree(tr);
    tr.debug_verify_consistency();
}

// Test insert_subtree
void test_insert_subtree() {
    std::cout << "\n=== Testing insert_subtree ===" << std::endl;
    StringLabeller labeller;

    tree<std::string, StringLabel> tr1;
    tr1.map_on(&labeller);
    auto root1 = tr1.set_head("source");
    auto subtree_root = tr1.append_child(root1, "subtree_root");
    tr1.append_child(subtree_root, "sub_child1");
    tr1.append_child(subtree_root, "sub_child2");

    tree<std::string, StringLabel> tr2;
    tr2.map_on(&labeller);
    auto root2 = tr2.set_head("target");
    tr2.append_child(root2, "child1");
    auto child2 = tr2.append_child(root2, "child2");
    tr2.append_child(root2, "child3");

    std::cout << "Source tree:" << std::endl;
    TreeTest::print_tree(tr1);

    std::cout << "Target tree before insert_subtree:" << std::endl;
    TreeTest::print_tree(tr2);

    tr2.insert_subtree(child2, subtree_root);

    std::cout << "Target tree after inserting subtree before child2:" << std::endl;
    TreeTest::print_tree(tr2);
    tr2.debug_verify_consistency();
}

// Test insert_after with const T&
void test_insert_after_value() {
    std::cout << "\n=== Testing insert_after (const T&) ===" << std::endl;
    StringLabeller labeller;

    tree<std::string, StringLabel> tr;
    tr.map_on(&labeller);
    auto root = tr.set_head("root");
    auto child1 = tr.append_child(root, "child1");
    tr.append_child(root, "child2");
    tr.append_child(root, "child3");

    std::cout << "Before insert_after:" << std::endl;
    TreeTest::print_tree(tr);

    tr.insert_after(child1, "after_child1");

    std::cout << "After insert_after child1:" << std::endl;
    TreeTest::print_tree(tr);
    tr.debug_verify_consistency();
}

// Test insert_after with T&&
void test_insert_after_move() {
    std::cout << "\n=== Testing insert_after (T&&) ===" << std::endl;
    StringLabeller labeller;

    tree<std::string, StringLabel> tr;
    tr.map_on(&labeller);
    auto root = tr.set_head("root");
    auto child1 = tr.append_child(root, "child1");
    tr.append_child(root, "child2");

    std::string value = "moved_after";
    tr.insert_after(child1, std::move(value));

    std::cout << "After insert_after with move:" << std::endl;
    TreeTest::print_tree(tr);
    tr.debug_verify_consistency();
}

// Test insert_subtree_after
void test_insert_subtree_after() {
    std::cout << "\n=== Testing insert_subtree_after ===" << std::endl;
    StringLabeller labeller;

    tree<std::string, StringLabel> tr1;
    tr1.map_on(&labeller);
    auto root1 = tr1.set_head("source");
    auto subtree_root = tr1.append_child(root1, "subtree_root");
    tr1.append_child(subtree_root, "sub_child1");
    tr1.append_child(subtree_root, "sub_child2");

    tree<std::string, StringLabel> tr2;
    tr2.map_on(&labeller);
    auto root2 = tr2.set_head("target");
    auto child1 = tr2.append_child(root2, "child1");
    tr2.append_child(root2, "child2");

    std::cout << "Target tree before insert_subtree_after:" << std::endl;
    TreeTest::print_tree(tr2);

    tr2.insert_subtree_after(child1, subtree_root);

    std::cout << "Target tree after inserting subtree after child1:" << std::endl;
    TreeTest::print_tree(tr2);
    tr2.debug_verify_consistency();
}

// Test replace with const T& (keeps children)
void test_replace_value() {
    std::cout << "\n=== Testing replace (const T&, keeps children) ===" << std::endl;
    StringLabeller labeller;

    tree<std::string, StringLabel> tr;
    tr.map_on(&labeller);
    auto root = tr.set_head("root");
    auto child = tr.append_child(root, "old_child");
    tr.append_child(child, "grandchild1");
    tr.append_child(child, "grandchild2");

    std::cout << "Before replace:" << std::endl;
    TreeTest::print_tree(tr);

    auto new_it = tr.replace(child, "new_child");

    std::cout << "After replace (children should be preserved):" << std::endl;
    TreeTest::print_tree(tr);
    std::cout << "New node value: " << *new_it << std::endl;
    tr.debug_verify_consistency();
}

// Test replace with iterator_base (replaces with subtree, keeps original children)
void test_replace_subtree() {
    std::cout << "\n=== Testing replace (with subtree) ===" << std::endl;
    StringLabeller labeller;

    tree<std::string, StringLabel> tr1;
    tr1.map_on(&labeller);
    auto root1 = tr1.set_head("source");
    auto subtree_root = tr1.append_child(root1, "replacement");
    tr1.append_child(subtree_root, "repl_child1");
    tr1.append_child(subtree_root, "repl_child2");

    tree<std::string, StringLabel> tr2;
    tr2.map_on(&labeller);
    auto root2 = tr2.set_head("target");
    auto old_node = tr2.append_child(root2, "to_be_replaced");
    tr2.append_child(old_node, "existing_child1");
    tr2.append_child(old_node, "existing_child2");

    std::cout << "Target tree before replace:" << std::endl;
    TreeTest::print_tree(tr2);

    tr2.replace(old_node, subtree_root);

    std::cout << "Target tree after replace (original children merged with replacement's children):" << std::endl;
    TreeTest::print_tree(tr2);
    tr2.debug_verify_consistency();
}

// Test replace sibling range
void test_replace_sibling_range() {
    std::cout << "\n=== Testing replace (sibling range) ===" << std::endl;
    StringLabeller labeller;

    tree<std::string, StringLabel> tr1;
    tr1.map_on(&labeller);
    auto root1 = tr1.set_head("source");
    auto new1 = tr1.append_child(root1, "new1");
    tr1.append_child(new1, "new1_child");
    auto new2 = tr1.append_child(root1, "new2");
    tr1.append_child(new2, "new2_child");

    tree<std::string, StringLabel> tr2;
    tr2.map_on(&labeller);
    auto root2 = tr2.set_head("target");
    tr2.append_child(root2, "old1");
    tr2.append_child(root2, "old2");
    tr2.append_child(root2, "old3");
    tr2.append_child(root2, "keep_this");

    std::cout << "Target tree before replace:" << std::endl;
    TreeTest::print_tree(tr2);

    auto orig_begin = tr2.begin(root2);
    auto orig_end = orig_begin;
    ++orig_end;
    ++orig_end;
    ++orig_end; // Points to old3's end

    auto new_begin = tr1.begin(root1);
    auto new_end = tr1.end(root1);

    tr2.replace(orig_begin, orig_end, new_begin, new_end);

    std::cout << "Target tree after replacing first 3 children:" << std::endl;
    TreeTest::print_tree(tr2);
    tr2.debug_verify_consistency();
}

// Test flatten (moves children to be siblings)
void test_flatten() {
    std::cout << "\n=== Testing flatten ===" << std::endl;
    StringLabeller labeller;

    tree<std::string, StringLabel> tr;
    tr.map_on(&labeller);
    auto root = tr.set_head("root");
    auto child = tr.append_child(root, "parent");
    tr.append_child(child, "grandchild1");
    tr.append_child(child, "grandchild2");
    tr.append_child(child, "grandchild3");
    tr.append_child(root, "sibling");

    std::cout << "Before flatten:" << std::endl;
    TreeTest::print_tree(tr);

    tr.flatten(child);

    std::cout << "After flatten (grandchildren become siblings of parent):" << std::endl;
    TreeTest::print_tree(tr);
    tr.debug_verify_consistency();
}

// Test reparent with sibling range (MOVE operation)
void test_reparent_range() {
    std::cout << "\n=== Testing reparent (sibling range - MOVE) ===" << std::endl;
    StringLabeller labeller;

    tree<std::string, StringLabel> tr;
    tr.map_on(&labeller);
    auto root = tr.set_head("root");
    auto child1 = tr.append_child(root, "child1");
    auto child2 = tr.append_child(root, "child2");
    tr.append_child(child2, "child2_kid");
    auto child3 = tr.append_child(root, "child3");
    auto new_parent = tr.append_child(root, "new_parent");

    std::cout << "Before reparent:" << std::endl;
    TreeTest::print_tree(tr);

    auto begin = tr.begin(root);
    auto end = begin;
    ++end;
    ++end; // Range covers child1 and child2

    tr.reparent(new_parent, begin, end);

    std::cout << "After reparent (child1 and child2 moved to new_parent):" << std::endl;
    TreeTest::print_tree(tr);
    tr.debug_verify_consistency();
}

// Test reparent from another node (MOVE all children)
void test_reparent_from_node() {
    std::cout << "\n=== Testing reparent (from node - MOVE all children) ===" << std::endl;
    StringLabeller labeller;

    tree<std::string, StringLabel> tr;
    tr.map_on(&labeller);
    auto root = tr.set_head("root");
    auto source = tr.append_child(root, "source");
    tr.append_child(source, "source_child1");
    tr.append_child(source, "source_child2");
    tr.append_child(source, "source_child3");
    auto dest = tr.append_child(root, "destination");
    tr.append_child(dest, "dest_existing");

    std::cout << "Before reparent:" << std::endl;
    TreeTest::print_tree(tr);

    tr.reparent(dest, source);

    std::cout << "After reparent (all children of source moved to destination):" << std::endl;
    TreeTest::print_tree(tr);
    tr.debug_verify_consistency();
}

// Test wrap single node
void test_wrap_single() {
    std::cout << "\n=== Testing wrap (single node) ===" << std::endl;
    StringLabeller labeller;

    tree<std::string, StringLabel> tr;
    tr.map_on(&labeller);
    auto root = tr.set_head("root");
    tr.append_child(root, "child1");
    auto child2 = tr.append_child(root, "child2");
    tr.append_child(child2, "grandchild1");
    tr.append_child(child2, "grandchild2");
    tr.append_child(root, "child3");

    std::cout << "Before wrap:" << std::endl;
    TreeTest::print_tree(tr);

    tr.wrap(child2, "wrapper");

    std::cout << "After wrap (child2 becomes child of wrapper):" << std::endl;
    TreeTest::print_tree(tr);
    tr.debug_verify_consistency();
}

// Test wrap range
void test_wrap_range() {
    std::cout << "\n=== Testing wrap (range) ===" << std::endl;
    StringLabeller labeller;

    tree<std::string, StringLabel> tr;
    tr.map_on(&labeller);
    auto root = tr.set_head("root");
    auto child1 = tr.append_child(root, "child1");
    tr.append_child(child1, "grandchild1");
    auto child2 = tr.append_child(root, "child2");
    auto child3 = tr.append_child(root, "child3");
    tr.append_child(root, "child4");

    std::cout << "Before wrap:" << std::endl;
    TreeTest::print_tree(tr);

    auto from = tr.begin(root);
    auto to = from;
    ++to;
    ++to;
    ++to; // Range covers child1, child2, child3

    tr.wrap(from, to, "wrapper");

    std::cout << "After wrap (child1-3 become children of wrapper):" << std::endl;
    TreeTest::print_tree(tr);
    tr.debug_verify_consistency();
}

// ===== MOVE OPERATIONS TESTS =====

// Test move_after
void test_move_after() {
    std::cout << "\n=== Testing move_after ===" << std::endl;
    StringLabeller labeller;

    tree<std::string, StringLabel> tr;
    tr.map_on(&labeller);
    auto root = tr.set_head("root");
    auto child1 = tr.append_child(root, "child1");
    tr.append_child(child1, "grandchild1");
    auto child2 = tr.append_child(root, "child2");
    auto child3 = tr.append_child(root, "child3");
    tr.append_child(child3, "grandchild3");

    std::cout << "Before move_after:" << std::endl;
    TreeTest::print_tree(tr);

    tr.move_after(child1, child3);

    std::cout << "After move_after (child3 moved after child1):" << std::endl;
    TreeTest::print_tree(tr);
    tr.debug_verify_consistency();
}

// Test move_before with iterator
void test_move_before_iter() {
    std::cout << "\n=== Testing move_before (iterator) ===" << std::endl;
    StringLabeller labeller;

    tree<std::string, StringLabel> tr;
    tr.map_on(&labeller);
    auto root = tr.set_head("root");
    auto child1 = tr.append_child(root, "child1");
    auto child2 = tr.append_child(root, "child2");
    tr.append_child(child2, "grandchild2a");
    tr.append_child(child2, "grandchild2b");
    auto child3 = tr.append_child(root, "child3");

    std::cout << "Before move_before:" << std::endl;
    TreeTest::print_tree(tr);

    tr.move_before(child3, child1);

    std::cout << "After move_before (child1 moved before child3):" << std::endl;
    TreeTest::print_tree(tr);
    tr.debug_verify_consistency();
}

// Test move_before with sibling_iterator
void test_move_before_sibling() {
    std::cout << "\n=== Testing move_before (sibling_iterator) ===" << std::endl;
    StringLabeller labeller;

    tree<std::string, StringLabel> tr;
    tr.map_on(&labeller);
    auto root = tr.set_head("root");
    tr.append_child(root, "child1");
    tr.append_child(root, "child2");
    tr.append_child(root, "child3");
    tr.append_child(root, "child4");

    std::cout << "Before move_before:" << std::endl;
    TreeTest::print_tree(tr);

    auto target = tr.begin(root);
    ++target;
    ++target; // Points to child3

    auto source = tr.begin(root); // Points to child1

    tr.move_before(target, source);

    std::cout << "After move_before using sibling_iterator (child1 before child3):" << std::endl;
    TreeTest::print_tree(tr);
    tr.debug_verify_consistency();
}

// Test move_ontop
void test_move_ontop() {
    std::cout << "\n=== Testing move_ontop ===" << std::endl;
    StringLabeller labeller;

    tree<std::string, StringLabel> tr;
    tr.map_on(&labeller);
    auto root = tr.set_head("root");
    auto child1 = tr.append_child(root, "child1");
    tr.append_child(child1, "grandchild1a");
    tr.append_child(child1, "grandchild1b");
    auto child2 = tr.append_child(root, "child2_to_erase");
    tr.append_child(child2, "grandchild2");
    auto child3 = tr.append_child(root, "child3");

    std::cout << "Before move_ontop:" << std::endl;
    TreeTest::print_tree(tr);

    tr.move_ontop(child2, child3);

    std::cout << "After move_ontop (child3 replaces child2, child2 erased):" << std::endl;
    TreeTest::print_tree(tr);
    tr.debug_verify_consistency();
}

// Test move_out
void test_move_out() {
    std::cout << "\n=== Testing move_out ===" << std::endl;
    StringLabeller labeller;

    tree<std::string, StringLabel> tr;
    tr.map_on(&labeller);
    auto root = tr.set_head("root");
    tr.append_child(root, "child1");
    auto child2 = tr.append_child(root, "child2");
    tr.append_child(child2, "grandchild2a");
    tr.append_child(child2, "grandchild2b");
    tr.append_child(root, "child3");

    std::cout << "Original tree:" << std::endl;
    TreeTest::print_tree(tr);

    tree<std::string, StringLabel> extracted = tr.move_out(child2);
    extracted.map_on(&labeller);

    std::cout << "Original tree after move_out (child2 removed):" << std::endl;
    TreeTest::print_tree(tr);
    tr.debug_verify_consistency();

    std::cout << "Extracted tree:" << std::endl;
    TreeTest::print_tree(extracted);
    extracted.debug_verify_consistency();
}

// Test move_in
void test_move_in() {
    std::cout << "\n=== Testing move_in ===" << std::endl;
    StringLabeller labeller;

    tree<std::string, StringLabel> tr1;
    tr1.map_on(&labeller);
    auto root1 = tr1.set_head("to_insert");
    tr1.append_child(root1, "insert_child1");
    tr1.append_child(root1, "insert_child2");

    tree<std::string, StringLabel> tr2;
    tr2.map_on(&labeller);
    auto root2 = tr2.set_head("target");
    auto child1 = tr2.append_child(root2, "child1");
    auto child2 = tr2.append_child(root2, "child2");

    std::cout << "Tree to move in:" << std::endl;
    TreeTest::print_tree(tr1);

    std::cout << "Target tree before move_in:" << std::endl;
    TreeTest::print_tree(tr2);

    tr2.move_in(child2, tr1);

    std::cout << "Target tree after move_in (inserted before child2):" << std::endl;
    TreeTest::print_tree(tr2);
    tr2.debug_verify_consistency();

    std::cout << "Source tree after move_in (should be empty):" << std::endl;
    TreeTest::print_tree(tr1);
}

// Test move_in_below
void test_move_in_below() {
    std::cout << "\n=== Testing move_in_below ===" << std::endl;
    StringLabeller labeller;

    tree<std::string, StringLabel> tr1;
    tr1.map_on(&labeller);
    auto root1 = tr1.set_head("to_insert");
    tr1.append_child(root1, "insert_child1");
    tr1.append_child(root1, "insert_child2");

    tree<std::string, StringLabel> tr2;
    tr2.map_on(&labeller);
    auto root2 = tr2.set_head("target");
    auto parent = tr2.append_child(root2, "parent");
    tr2.append_child(parent, "existing_child1");
    tr2.append_child(parent, "existing_child2");

    std::cout << "Tree to move in:" << std::endl;
    TreeTest::print_tree(tr1);

    std::cout << "Target tree before move_in_below:" << std::endl;
    TreeTest::print_tree(tr2);

    tr2.move_in_below(parent, tr1);

    std::cout << "Target tree after move_in_below (inserted as last child of parent):" << std::endl;
    TreeTest::print_tree(tr2);
    tr2.debug_verify_consistency();

    std::cout << "Source tree after move_in_below (should be empty):" << std::endl;
    TreeTest::print_tree(tr1);
}

// Test move_in_as_nth_child
void test_move_in_as_nth_child() {
    std::cout << "\n=== Testing move_in_as_nth_child ===" << std::endl;
    StringLabeller labeller;

    tree<std::string, StringLabel> tr1;
    tr1.map_on(&labeller);
    auto root1 = tr1.set_head("to_insert");
    tr1.append_child(root1, "insert_child1");
    tr1.append_child(root1, "insert_child2");

    tree<std::string, StringLabel> tr2;
    tr2.map_on(&labeller);
    auto root2 = tr2.set_head("target");
    auto parent = tr2.append_child(root2, "parent");
    tr2.append_child(parent, "child0");
    tr2.append_child(parent, "child1");
    tr2.append_child(parent, "child2");
    tr2.append_child(parent, "child3");

    std::cout << "Tree to move in:" << std::endl;
    TreeTest::print_tree(tr1);

    std::cout << "Target tree before move_in_as_nth_child:" << std::endl;
    TreeTest::print_tree(tr2);

    tr2.move_in_as_nth_child(parent, 2, tr1);

    std::cout << "Target tree after move_in_as_nth_child (inserted as 2nd child):" << std::endl;
    TreeTest::print_tree(tr2);
    tr2.debug_verify_consistency();

    std::cout << "Source tree after move_in_as_nth_child (should be empty):" << std::endl;
    TreeTest::print_tree(tr1);
}

// Test move operations with complex subtrees
void test_move_complex_subtree() {
    std::cout << "\n=== Testing move with complex subtree ===" << std::endl;
    StringLabeller labeller;

    tree<std::string, StringLabel> tr;
    tr.map_on(&labeller);
    auto root = tr.set_head("root");
    auto branch1 = tr.append_child(root, "branch1");
    auto node1 = tr.append_child(branch1, "node1");
    tr.append_child(node1, "leaf1a");
    tr.append_child(node1, "leaf1b");
    auto node2 = tr.append_child(branch1, "node2");
    tr.append_child(node2, "leaf2");

    auto branch2 = tr.append_child(root, "branch2");
    auto node3 = tr.append_child(branch2, "node3");

    std::cout << "Before moving complex subtree:" << std::endl;
    TreeTest::print_tree(tr);

    tr.move_after(node3, node1);

    std::cout << "After move_after (node1 with entire subtree moved after node3):" << std::endl;
    TreeTest::print_tree(tr);
    tr.debug_verify_consistency();
}

// ===== MERGE AND SORT TESTS =====

// Test merge with sibling ranges
void test_merge_sibling_range() {
    std::cout << "\n=== Testing merge (sibling ranges) ===" << std::endl;
    StringLabeller labeller;

    tree<std::string, StringLabel> tr1;
    tr1.map_on(&labeller);
    auto root1 = tr1.set_head("root1");
    auto a = tr1.append_child(root1, "a");
    tr1.append_child(a, "a1");
    tr1.append_child(a, "a2");
    auto b = tr1.append_child(root1, "b");
    tr1.append_child(b, "b1");

    tree<std::string, StringLabel> tr2;
    tr2.map_on(&labeller);
    auto root2 = tr2.set_head("root2");
    auto a2 = tr2.append_child(root2, "a");
    tr2.append_child(a2, "a2");  // Duplicate
    tr2.append_child(a2, "a3");  // New
    auto c = tr2.append_child(root2, "c");
    tr2.append_child(c, "c1");

    std::cout << "Tree 1 (destination):" << std::endl;
    TreeTest::print_tree(tr1);

    std::cout << "Tree 2 (source):" << std::endl;
    TreeTest::print_tree(tr2);

    tr1.merge(tr1.begin(root1), tr1.end(root1), tr2.begin(root2), tr2.end(root2), false);

    std::cout << "Tree 1 after merge (duplicate_leaves=false):" << std::endl;
    TreeTest::print_tree(tr1);
    tr1.debug_verify_consistency();
}

// Test merge with duplicate_leaves=true
void test_merge_duplicate_leaves() {
    std::cout << "\n=== Testing merge (duplicate_leaves=true) ===" << std::endl;
    StringLabeller labeller;

    tree<std::string, StringLabel> tr1;
    tr1.map_on(&labeller);
    auto root1 = tr1.set_head("root1");
    auto a = tr1.append_child(root1, "a");
    tr1.append_child(a, "leaf");

    tree<std::string, StringLabel> tr2;
    tr2.map_on(&labeller);
    auto root2 = tr2.set_head("root2");
    auto a2 = tr2.append_child(root2, "a");
    tr2.append_child(a2, "leaf");  // Same leaf

    std::cout << "Tree 1 (destination):" << std::endl;
    TreeTest::print_tree(tr1);

    std::cout << "Tree 2 (source):" << std::endl;
    TreeTest::print_tree(tr2);

    tr1.merge(tr1.begin(root1), tr1.end(root1), tr2.begin(root2), tr2.end(root2), true);

    std::cout << "Tree 1 after merge (duplicate_leaves=true - should have two 'leaf' nodes):" << std::endl;
    TreeTest::print_tree(tr1);
    tr1.debug_verify_consistency();
}

// Test merge with iterator positions
void test_merge_iterator() {
    std::cout << "\n=== Testing merge (iterator to, iterator from) ===" << std::endl;
    StringLabeller labeller;

    tree<std::string, StringLabel> tr1;
    tr1.map_on(&labeller);
    auto root1 = tr1.set_head("root");
    auto branch1 = tr1.append_child(root1, "branch");
    tr1.append_child(branch1, "existing1");
    tr1.append_child(branch1, "existing2");

    tree<std::string, StringLabel> tr2;
    tr2.map_on(&labeller);
    auto root2 = tr2.set_head("root");
    auto branch2 = tr2.append_child(root2, "branch");
    tr2.append_child(branch2, "existing1");  // Duplicate
    tr2.append_child(branch2, "new_item");   // New

    std::cout << "Tree 1 (destination):" << std::endl;
    TreeTest::print_tree(tr1);

    std::cout << "Tree 2 (source):" << std::endl;
    TreeTest::print_tree(tr2);

    tr1.merge(branch1, branch2, false);

    std::cout << "Tree 1 after merge (branch1 <- branch2):" << std::endl;
    TreeTest::print_tree(tr1);
    tr1.debug_verify_consistency();
}

// Test sort with default comparison
void test_sort_default() {
    std::cout << "\n=== Testing sort (default comparison) ===" << std::endl;
    StringLabeller labeller;

    tree<std::string, StringLabel> tr;
    tr.map_on(&labeller);
    auto root = tr.set_head("root");
    tr.append_child(root, "delta");
    tr.append_child(root, "alpha");
    tr.append_child(root, "charlie");
    tr.append_child(root, "bravo");

    std::cout << "Before sort:" << std::endl;
    TreeTest::print_tree(tr);

    tr.sort(tr.begin(root), tr.end(root), false);

    std::cout << "After sort (should be alphabetical):" << std::endl;
    TreeTest::print_tree(tr);
    tr.debug_verify_consistency();
}

// Test sort with deep=true
void test_sort_deep() {
    std::cout << "\n=== Testing sort (deep=true) ===" << std::endl;
    StringLabeller labeller;

    tree<std::string, StringLabel> tr;
    tr.map_on(&labeller);
    auto root = tr.set_head("root");
    auto b = tr.append_child(root, "b");
    tr.append_child(b, "b3");
    tr.append_child(b, "b1");
    tr.append_child(b, "b2");
    auto a = tr.append_child(root, "a");
    tr.append_child(a, "a2");
    tr.append_child(a, "a1");

    std::cout << "Before deep sort:" << std::endl;
    TreeTest::print_tree(tr);

    tr.sort(tr.begin(root), tr.end(root), true);

    std::cout << "After deep sort (all levels sorted):" << std::endl;
    TreeTest::print_tree(tr);
    tr.debug_verify_consistency();
}

// Test sort with custom comparator
void test_sort_custom_comparator() {
    std::cout << "\n=== Testing sort (custom comparator - reverse order) ===" << std::endl;
    StringLabeller labeller;

    tree<std::string, StringLabel> tr;
    tr.map_on(&labeller);
    auto root = tr.set_head("root");
    tr.append_child(root, "alpha");
    tr.append_child(root, "bravo");
    tr.append_child(root, "charlie");
    tr.append_child(root, "delta");

    std::cout << "Before sort:" << std::endl;
    TreeTest::print_tree(tr);

    // Sort in reverse order
    tr.sort(tr.begin(root), tr.end(root), std::greater<std::string>(), false);

    std::cout << "After sort (reverse alphabetical):" << std::endl;
    TreeTest::print_tree(tr);
    tr.debug_verify_consistency();
}

// Test sort with subtrees (children move with their parents)
void test_sort_with_subtrees() {
    std::cout << "\n=== Testing sort (subtrees move with parents) ===" << std::endl;
    StringLabeller labeller;

    tree<std::string, StringLabel> tr;
    tr.map_on(&labeller);
    auto root = tr.set_head("root");
    auto z = tr.append_child(root, "z_parent");
    tr.append_child(z, "z_child1");
    tr.append_child(z, "z_child2");
    auto a = tr.append_child(root, "a_parent");
    tr.append_child(a, "a_child1");
    tr.append_child(a, "a_child2");
    auto m = tr.append_child(root, "m_parent");
    tr.append_child(m, "m_child1");

    std::cout << "Before sort:" << std::endl;
    TreeTest::print_tree(tr);

    tr.sort(tr.begin(root), tr.end(root), false);

    std::cout << "After sort (children should stay with their parents):" << std::endl;
    TreeTest::print_tree(tr);
    tr.debug_verify_consistency();
}

// ===== SUBTREE AND SWAP TESTS =====

// Test subtree extraction returning new tree
void test_subtree_return() {
    std::cout << "\n=== Testing subtree (returns new tree) ===" << std::endl;
    StringLabeller labeller;

    tree<std::string, StringLabel> tr;
    tr.map_on(&labeller);
    auto root = tr.set_head("root");
    auto child1 = tr.append_child(root, "child1");
    tr.append_child(child1, "grandchild1a");
    tr.append_child(child1, "grandchild1b");
    auto child2 = tr.append_child(root, "child2");
    tr.append_child(child2, "grandchild2");
    auto child3 = tr.append_child(root, "child3");
    tr.append_child(child3, "grandchild3");

    std::cout << "Original tree:" << std::endl;
    TreeTest::print_tree(tr);

    // Extract child1 and child2 (not including child3)
    auto from = tr.begin(root);
    auto to = from;
    ++to;
    ++to; // Points to child3

    tree<std::string, StringLabel> extracted = tr.subtree(from, to);
    extracted.map_on(&labeller);

    std::cout << "Extracted subtree (child1 and child2 with their children):" << std::endl;
    TreeTest::print_tree(extracted);
    extracted.debug_verify_consistency();

    std::cout << "Original tree (should be unchanged - subtree is a copy):" << std::endl;
    TreeTest::print_tree(tr);
    tr.debug_verify_consistency();
}

// Test subtree extraction into existing tree
void test_subtree_into_existing() {
    std::cout << "\n=== Testing subtree (into existing tree) ===" << std::endl;
    StringLabeller labeller;

    tree<std::string, StringLabel> tr;
    tr.map_on(&labeller);
    auto root = tr.set_head("root");
    auto child1 = tr.append_child(root, "child1");
    tr.append_child(child1, "grandchild1");
    auto child2 = tr.append_child(root, "child2");
    tr.append_child(child2, "grandchild2a");
    tr.append_child(child2, "grandchild2b");
    tr.append_child(root, "child3");

    std::cout << "Original tree:" << std::endl;
    TreeTest::print_tree(tr);

    tree<std::string, StringLabel> target;
    target.map_on(&labeller);

    auto from = tr.begin(root);
    ++from; // Points to child2
    auto to = from;
    ++to; // Points to child3

    tr.subtree(target, from, to);

    std::cout << "Extracted into target (just child2 and its children):" << std::endl;
    TreeTest::print_tree(target);
    target.debug_verify_consistency();

    std::cout << "Original tree (unchanged):" << std::endl;
    TreeTest::print_tree(tr);
    tr.debug_verify_consistency();
}

// Test swap with sibling
void test_swap_sibling() {
    std::cout << "\n=== Testing swap (with sibling) ===" << std::endl;
    StringLabeller labeller;

    tree<std::string, StringLabel> tr;
    tr.map_on(&labeller);
    auto root = tr.set_head("root");
    auto child1 = tr.append_child(root, "child1");
    tr.append_child(child1, "grandchild1a");
    tr.append_child(child1, "grandchild1b");
    auto child2 = tr.append_child(root, "child2");
    tr.append_child(child2, "grandchild2");
    tr.append_child(root, "child3");

    std::cout << "Before swap:" << std::endl;
    TreeTest::print_tree(tr);

    auto sib = tr.begin(root); // Points to child1
    tr.swap(sib);

    std::cout << "After swap(child1) - swapped with next sibling child2:" << std::endl;
    TreeTest::print_tree(tr);
    tr.debug_verify_consistency();
}

// Test swap with sibling when no sibling present
void test_swap_sibling_no_sibling() {
    std::cout << "\n=== Testing swap (no sibling - should do nothing) ===" << std::endl;
    StringLabeller labeller;

    tree<std::string, StringLabel> tr;
    tr.map_on(&labeller);
    auto root = tr.set_head("root");
    auto only_child = tr.append_child(root, "only_child");
    tr.append_child(only_child, "grandchild");

    std::cout << "Before swap (only one child):" << std::endl;
    TreeTest::print_tree(tr);

    auto sib = tr.begin(root);
    tr.swap(sib);

    std::cout << "After swap (should be unchanged - no sibling):" << std::endl;
    TreeTest::print_tree(tr);
    tr.debug_verify_consistency();
}

// Test swap two arbitrary iterators
void test_swap_iterators() {
    std::cout << "\n=== Testing swap (two iterators) ===" << std::endl;
    StringLabeller labeller;

    tree<std::string, StringLabel> tr;
    tr.map_on(&labeller);
    auto root = tr.set_head("root");
    auto branch1 = tr.append_child(root, "branch1");
    auto node1 = tr.append_child(branch1, "node1");
    tr.append_child(node1, "leaf1a");
    tr.append_child(node1, "leaf1b");
    auto node2 = tr.append_child(branch1, "node2");

    auto branch2 = tr.append_child(root, "branch2");
    auto node3 = tr.append_child(branch2, "node3");
    tr.append_child(node3, "leaf3");

    std::cout << "Before swap:" << std::endl;
    TreeTest::print_tree(tr);

    // Swap node1 (with its children) and node3 (with its children)
    tr.swap(node1, node3);

    std::cout << "After swap(node1, node3) - subtrees exchanged:" << std::endl;
    TreeTest::print_tree(tr);
    tr.debug_verify_consistency();

    // Verify iterators still point to same nodes
    std::cout << "node1 iterator now points to: " << *node1 << std::endl;
    std::cout << "node3 iterator now points to: " << *node3 << std::endl;
}

// Test swap between different levels
void test_swap_different_levels() {
    std::cout << "\n=== Testing swap (different tree levels) ===" << std::endl;
    StringLabeller labeller;

    tree<std::string, StringLabel> tr;
    tr.map_on(&labeller);
    auto root = tr.set_head("root");
    auto child1 = tr.append_child(root, "child1");
    auto grandchild = tr.append_child(child1, "grandchild");
    tr.append_child(grandchild, "great_grandchild");
    auto child2 = tr.append_child(root, "child2");
    tr.append_child(child2, "child2_kid");

    std::cout << "Before swap:" << std::endl;
    TreeTest::print_tree(tr);

    // Swap grandchild (deep) with child2 (shallow)
    tr.swap(grandchild, child2);

    std::cout << "After swap(grandchild, child2) - nodes at different levels swapped:" << std::endl;
    TreeTest::print_tree(tr);
    tr.debug_verify_consistency();
}

// Test swap preserves iterator validity
void test_swap_iterator_validity() {
    std::cout << "\n=== Testing swap (iterator validity) ===" << std::endl;
    StringLabeller labeller;

    tree<std::string, StringLabel> tr;
    tr.map_on(&labeller);
    auto root = tr.set_head("root");
    auto a = tr.append_child(root, "A");
    tr.append_child(a, "A1");
    tr.append_child(a, "A2");
    auto b = tr.append_child(root, "B");
    tr.append_child(b, "B1");

    std::cout << "Before swap:" << std::endl;
    TreeTest::print_tree(tr);
    std::cout << "Iterator 'a' points to: " << *a << std::endl;
    std::cout << "Iterator 'b' points to: " << *b << std::endl;

    tr.swap(a, b);

    std::cout << "After swap:" << std::endl;
    TreeTest::print_tree(tr);
    std::cout << "Iterator 'a' still points to: " << *a << " (should still be 'A')" << std::endl;
    std::cout << "Iterator 'b' still points to: " << *b << " (should still be 'B')" << std::endl;
    tr.debug_verify_consistency();
}

int main0() {
    test_reparent_range();
    return 0;
}

int main() {
    std::cout << "========================================" << std::endl;
    std::cout << "PART 0: ERASE OPERATIONS TESTS" << std::endl;
    std::cout << "========================================" << std::endl;

    test_erase_single();
    test_erase_subtree();
    test_erase_children();
    test_erase_children_empty();
    test_erase_right_siblings();
    test_erase_left_siblings();
    test_erase_right_siblings_none();
    test_erase_left_siblings_none();

    std::cout << "\n========================================" << std::endl;
    std::cout << "PART 1: CHILD INSERTION TESTS" << std::endl;
    std::cout << "========================================" << std::endl;

    test_append_child_empty();
    test_prepend_child_empty();
    test_append_child_value();
    test_append_child_move();
    test_prepend_child_value();
    test_prepend_child_move();
    test_append_child_subtree();
    test_prepend_child_subtree();
    test_append_children_range();
    test_prepend_children_range();
    test_mixed_operations();

    std::cout << "\n========================================" << std::endl;
    std::cout << "PART 2: INSERT/REPLACE/REPARENT/WRAP TESTS" << std::endl;
    std::cout << "========================================" << std::endl;

    test_set_head_value();
    test_set_head_move();
    test_insert_sibling_value();
    test_insert_sibling_move();
    test_insert_sibling_iterator();
    test_insert_subtree();
    test_insert_after_value();
    test_insert_after_move();
    test_insert_subtree_after();
    test_replace_value();
    test_replace_subtree();
    test_replace_sibling_range();
    test_flatten();
    test_reparent_range();
    test_reparent_from_node();
    test_wrap_single();
    test_wrap_range();

    std::cout << "\n========================================" << std::endl;
    std::cout << "PART 3: MOVE OPERATIONS TESTS" << std::endl;
    std::cout << "========================================" << std::endl;

    test_move_after();
    test_move_before_iter();
    test_move_before_sibling();
    test_move_ontop();
    test_move_out();
    test_move_in();
    test_move_in_below();
    test_move_in_as_nth_child();
    test_move_complex_subtree();

    std::cout << "\n========================================" << std::endl;
    std::cout << "PART 4: MERGE AND SORT TESTS" << std::endl;
    std::cout << "========================================" << std::endl;

    test_merge_sibling_range();
    test_merge_duplicate_leaves();
    test_merge_iterator();
    test_sort_default();
    test_sort_deep();
    test_sort_custom_comparator();
    test_sort_with_subtrees();

    std::cout << "\n========================================" << std::endl;
    std::cout << "PART 5: SUBTREE AND SWAP TESTS" << std::endl;
    std::cout << "========================================" << std::endl;

    test_subtree_return();
    test_subtree_into_existing();
    test_swap_sibling();
    test_swap_sibling_no_sibling();
    test_swap_iterators();
    test_swap_different_levels();
    test_swap_iterator_validity();

    std::cout << "\n========================================" << std::endl;
    std::cout << "ALL TESTS COMPLETED SUCCESSFULLY" << std::endl;
    std::cout << "========================================" << std::endl;
    return 0;
}
