#include "tree.hh"
#include "test_data.h"
#include "string_labeller.h"
#include <iostream>

int main() {
    StringLabeller labeller;
    std::cout << "Creating tree..." << std::endl;
    {
        tree<StringData> tr;
        tr.map_on(&labeller);
        tr.set_head(StringData("root"));
        std::cout << "Tree created and mapped" << std::endl;
    }
    std::cout << "Tree destroyed successfully" << std::endl;
    return 0;
}
