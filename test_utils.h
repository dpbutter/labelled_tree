#ifndef TEST_UTILS_H
#define TEST_UTILS_H

#include "tree.hh"

#include <iostream>
#include <sstream>
#include <map>
#include <set>
#include <vector>

#include "string_labeller.h"

/**
 * Verification utilities for testing mapped trees.
 */
class TreeTest {
public:
    using TreeType = tree<std::string, StringLabel>;
    using NodeType = tree_node_<std::string, StringLabel>;
    using IterType = TreeType::pre_order_iterator;

    /**
     * Print tree structure for debugging
     */
    static void print_tree(const TreeType& tr, std::ostream& os = std::cout) {
        if (tr.empty()) {
            os << "(empty tree)" << std::endl;
            return;
        }

        for (auto it = tr.begin(); it != tr.end(); ++it) {
            int depth = tr.depth(it);
            for (int i = 0; i < depth; ++i) {
                os << "  ";
            }
            os << *it << " [ " << it.node->label() <<" ]";
            os << std::endl;
        }
    }

};

#endif // TEST_UTILS_H
