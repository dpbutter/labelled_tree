#include "tree.hh"
#include "test_data.h"
#include "string_labeller.h"
#include <iostream>

int main() {
    StringLabeller labeller;
    std::cout << "Creating tree..." << std::endl;
    tree<StringData> tr;
    tr.map_on(&labeller);
    auto root = tr.set_head(StringData("root"));
    auto child1 = tr.append_child(root, StringData("child1"));
    
    std::cout << "Moving out subtree..." << std::endl;
    tree<StringData> subtree = tr.move_out(child1);
    
    std::cout << "Destroying subtree (not mapped)..." << std::endl;
    // subtree is not mapped
    
    std::cout << "Success!" << std::endl;
    return 0;
}
