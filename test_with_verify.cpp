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
    tr.append_child(child1, StringData("grandchild1"));
    auto child2 = tr.append_child(root, StringData("child2"));
    
    std::string err;
    if (!MapVerifier::verify_all(tr, err)) {
        std::cerr << "Verify failed: " << err << std::endl;
        return 1;
    }

    // Move out child1 subtree
    tree<StringData> subtree = tr.move_out(child1);
    
    if (!MapVerifier::verify_all(tr, err)) {
        std::cerr << "Verify after move_out failed: " << err << std::endl;
        return 1;
    }

    subtree.map_on(&labeller);
    
    if (!MapVerifier::verify_all(subtree, err)) {
        std::cerr << "Verify subtree failed: " << err << std::endl;
        return 1;
    }

    // Move it back in
    tr.move_in(child2, subtree);
    
    if (!MapVerifier::verify_all(tr, err)) {
        std::cerr << "Verify after move_in failed: " << err << std::endl;
        return 1;
    }

    std::cout << "All verifications passed!" << std::endl;
    return 0;
}
