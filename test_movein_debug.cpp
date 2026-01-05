#include "tree.hh"
#include "test_data.h"
#include "string_labeller.h"
#include <iostream>

int main() {
    tree<StringData> tr;
    StringLabeller labeller;
    
    std::cout << "1. Mapping main tree..." << std::endl;
    tr.map_on(&labeller);

    std::cout << "2. Setting head..." << std::endl;
    auto root = tr.set_head(StringData("root"));
    
    std::cout << "3. Adding child1..." << std::endl;
    auto child1 = tr.append_child(root, StringData("child1"));
    
    std::cout << "4. Adding grandchild1..." << std::endl;
    tr.append_child(child1, StringData("grandchild1"));
    
    std::cout << "5. Adding child2..." << std::endl;
    auto child2 = tr.append_child(root, StringData("child2"));

    std::cout << "6. Moving out child1..." << std::endl;
    tree<StringData> subtree = tr.move_out(child1);
    
    std::cout << "7. Mapping subtree..." << std::endl;
    subtree.map_on(&labeller);

    std::cout << "8. About to call move_in..." << std::endl;
    std::cout << "   child2 is valid: " << (child2 != tr.end()) << std::endl;
    std::cout << "   subtree size: " << subtree.size() << std::endl;
    std::cout << "   subtree empty: " << subtree.empty() << std::endl;
    
    std::cout << "9. Calling move_in..." << std::endl;
    tr.move_in(child2, subtree);
    
    std::cout << "10. move_in completed!" << std::endl;
    
    return 0;
}
