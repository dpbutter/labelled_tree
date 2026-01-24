#ifndef STRING_LABELLER_H
#define STRING_LABELLER_H

#include "tree.hh"

typedef std::string StringLabel;

/**
 * SubtreeLabeller implementation for StringData.
 * Uses the string value itself as the label.
 */
class StringLabeller : public SubtreeLabeller<std::string, std::string> {
public:
    /**
     * Return the label for a std::string node
     */
    std::string label(tree_node_<std::string, std::string>* n) override {
        assert(n);
        std::string lbl = n->data;
        auto child = n->first_child;
        if (child) {
            lbl += "_{ ";
            while (child) {
                lbl += label(child) + " ";
                child = child->next_sibling;
            }
            lbl += "}";
            }
        return lbl;
        }
};



#endif // STRING_LABELLER_H
