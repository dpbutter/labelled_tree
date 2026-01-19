#include "tree.hh"
#include "string_data.h"
#include "string_labeller.h"
#include "test_utils.h"
#include <iostream>

int main() {
    tree<StringData> tr;
    StringLabeller labeller;
    tr.map_on(&labeller);

    auto root = tr.set_head(StringData("root"));
    tr.debug_verify_consistency();
    std::cout << "After set_head, size: " << tr.size() << std::endl;
    tr.debug_verify_consistency();
    
    auto child1 = tr.append_child(root, StringData("child1"));
    tr.debug_verify_consistency();
    std::cout << "After append child1, size: " << tr.size() << std::endl;
    
    tr.append_child(child1, StringData("grandchild1"));
    tr.debug_verify_consistency();
    std::cout << "After append grandchild1, size: " << tr.size() << std::endl;
    
    auto child2 = tr.append_child(root, StringData("child2"));
    tr.debug_verify_consistency();
    std::cout << "After append child2, size: " << tr.size() << std::endl;
    
    std::cout << "Before move_out:" << std::endl;
    MapVerifier::print_tree(tr);
    
    std::cout << "\nCalling move_out(child1)..." << std::endl;
    tree<StringData> subtree = tr.move_out(child1);
    
    std::cout << "After move_out, tr.size: " << tr.size() << std::endl;
    tr.debug_verify_consistency();
    std::cout << "After move_out, subtree.size: " << subtree.size() << std::endl;
    subtree.debug_verify_consistency();
    
    std::cout << "\nOriginal tree after move_out:" << std::endl;
    MapVerifier::print_tree(tr);
    
    std::cout << "\nSubtree:" << std::endl;
    MapVerifier::print_tree(subtree);
    
    std::cout << "\nMapping subtree..." << std::endl;
    subtree.map_on(&labeller);
    subtree.debug_verify_consistency();
    
    std::cout << "Success!" << std::endl;
    return 0;
}
