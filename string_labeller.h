#ifndef STRING_LABELLER_H
#define STRING_LABELLER_H

#include "tree.hh"
#include "test_data.h"

/**
 * SubtreeLabeller implementation for StringData.
 * Uses the string value itself as the label.
 */
class StringLabeller : public SubtreeLabeller<StringData> {
public:
    /**
     * Get the label for a node.
     * Returns the string value as the label.
     */
    std::string get_label(tree_node_<StringData>* n) const override {
        if (n && n->data.is_labelled()) {
            return n->data.label();
        }
        return "";
    }

    /**
     * Label a node by setting its labelled flag and returning its value.
     * This marks the node as labelled and returns the string value.
     */
    std::string label(tree_node_<StringData>* n) override {
        if (n) {
            n->data.set_labelled(true);
            return n->data.value();
        }
        return "";
    }
};

#endif // STRING_LABELLER_H
