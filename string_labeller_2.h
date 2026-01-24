#ifndef STRING_LABELLER_H
#define STRING_LABELLER_H

#include "tree.hh"
#include <sstream>

typedef int StringLabel;

/**
 * SubtreeLabeller implementation for StringData.
 * Uses the string value itself as the label.
 */
class StringLabeller : public SubtreeLabeller<std::string, StringLabel> {
public:
    /**
     * Return the label for a std::string node
     */
    StringLabel label(tree_node_<std::string, StringLabel>* n) override {
        assert(n);
        std::string lbl = n->data;
        auto child = n->first_child;
        if (child) {
            lbl += "_{ ";
            while (child) {
                std::ostringstream oss;
                oss << label(child);
                lbl += oss.str() + " ";
                child = child->next_sibling;
            }
            lbl += "}";
            }
        return lbl.length();
        }
};



#endif // STRING_LABELLER_H
