#include "tree.hh"
#include "test_data.h"
#include "string_labeller.h"
#include "test_utils.h"
#include <iostream>

int main() {
    tree<StringData> tr;
    StringLabeller labeller;
    tr.map_on(&labeller);

    auto root = tr.set_head(StringData("root"));
    auto child1 = tr.append_child(root, StringData("child1"));
    
    std::cout << "Before subtree creation:" << std::endl;
    MapVerifier::print_tree(tr);
    std::cout << "child1 has " << tr.number_of_children(child1) << " children" << std::endl;

    tree<StringData> subtree;
    subtree.set_head(StringData("subtree_root"));
    subtree.append_child(subtree.begin(), StringData("subtree_child"));

    std::cout << "\nSubtree:" << std::endl;
    MapVerifier::print_tree(subtree);

    subtree.map_on(&labeller);

    std::cout << "\nCalling move_in_below..." << std::endl;
    tr.move_in_below(child1, subtree);
    
    std::cout << "\nAfter move_in_below:" << std::endl;
    MapVerifier::print_tree(tr);
    std::cout << "Tree size: " << tr.size() << std::endl;
    std::cout << "child1 has " << tr.number_of_children(child1) << " children" << std::endl;
    
    return 0;
}
