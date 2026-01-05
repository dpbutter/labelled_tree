#include "tree.hh"
#include "test_data.h"
#include "string_labeller.h"
#include <iostream>

int main() {
    StringLabeller labeller;
    tree<StringData> tr;
    tr.map_on(&labeller);
    auto root = tr.set_head(StringData("root"));
    auto child1 = tr.append_child(root, StringData("child1"));
    
    tree<StringData> subtree = tr.move_out(child1);
    subtree.map_on(&labeller);
    
    std::cout << "Success!" << std::endl;
    std::cout << "Really!" << std::endl;
    std::cerr << "Also works" << std::endl;
    
    return 0;
}
