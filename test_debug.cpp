#include "tree.hh"
#include "string_labeller.h"
#include "test_utils.h"
#include <iostream>

int main() {
    std::cout << "=== Test 1: Subtree from tree WITHOUT nodemap ===" << std::endl;
    {
        tree<std::string, std::string> tr1;
        auto root = tr1.set_head("a");
        auto child1 = tr1.append_child(root, "b1");
        tr1.append_child(child1, "c1");
        tr1.append_child(child1, "c2");
        
        std::cout << "tr1:" << std::endl;
        TreeTest::print_tree(tr1);
        
        tree<std::string, std::string> tr2(child1);
        std::cout << "tr2:" << std::endl;
        TreeTest::print_tree(tr2);
        
        std::cout << "Destroying tr2..." << std::endl;
    }
    std::cout << "tr1 and tr2 destroyed successfully!\n" << std::endl;
    
    std::cout << "=== Test 2: Subtree from tree WITH nodemap ===" << std::endl;
    {
        StringLabeller labeller;
        tree<std::string, std::string> tr1;
        tr1.map_on(&labeller);
        
        auto root = tr1.set_head("a");
        auto child1 = tr1.append_child(root, "b1");
        tr1.append_child(child1, "c1");
        tr1.append_child(child1, "c2");
        
        std::cout << "tr1:" << std::endl;
        TreeTest::print_tree(tr1);
        
        tree<std::string, std::string> tr2(child1);
        std::cout << "tr2:" << std::endl;
        TreeTest::print_tree(tr2);
        
        std::cout << "Destroying tr2..." << std::endl;
    }
    std::cout << "tr1 destroyed - should crash here..." << std::endl;
    
    return 0;
}
