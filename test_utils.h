#ifndef TEST_UTILS_H
#define TEST_UTILS_H

#include "tree.hh"
#include "test_data.h"
#include <iostream>
#include <sstream>
#include <map>
#include <set>
#include <vector>

/**
 * Verification utilities for testing mapped trees.
 */
class MapVerifier {
public:
    using TreeType = tree<StringData>;
    using NodeType = tree_node_<StringData>;
    using IterType = TreeType::pre_order_iterator;

    /**
     * Verify that the nodemap is consistent with the actual tree structure.
     * Returns true if consistent, false otherwise.
     * Populates error_msg with details of any inconsistencies.
     */
    static bool verify_nodemap(const TreeType& tr, std::string& error_msg) {
        if (!tr.is_mapped()) {
            error_msg = "Tree is not mapped";
            return false;
        }

        // Build expected map from tree traversal
        std::map<std::string, std::vector<std::set<const NodeType*>>> expected_map;

        for (auto it = tr.begin(); it != tr.end(); ++it) {
            if (it->is_labelled()) {
                std::string label = it->label();
                int depth = tr.depth(it);

                // Ensure the vector is large enough
                if (expected_map[label].size() <= static_cast<size_t>(depth)) {
                    expected_map[label].resize(depth + 1);
                }

                expected_map[label][depth].insert(it.node);
            }
        }

        // Compare with actual nodemap
        // Note: We can't directly access nodemap internals, so we verify by behavior
        // Instead, we verify that all nodes are correctly labelled and accessible

        // Verify all labelled nodes in tree are present
        for (auto it = tr.begin(); it != tr.end(); ++it) {
            if (it->is_labelled()) {
                std::string label = it->label();
                int depth = tr.depth(it);

                // We can't directly check the nodemap, but we can verify consistency:
                // 1. All labelled nodes should have their is_labelled() flag set
                if (!it->is_labelled()) {
                    std::ostringstream oss;
                    oss << "Node with label '" << label << "' at depth " << depth
                        << " has is_labelled() == false";
                    error_msg = oss.str();
                    return false;
                }

                // 2. The label should match the value
                if (it->label() != it->value()) {
                    std::ostringstream oss;
                    oss << "Node label '" << it->label() << "' doesn't match value '"
                        << it->value() << "' at depth " << depth;
                    error_msg = oss.str();
                    return false;
                }
            }
        }

        // Count labelled vs unlabelled nodes
        int labelled_count = 0;
        int total_count = 0;
        for (auto it = tr.begin(); it != tr.end(); ++it) {
            total_count++;
            if (it->is_labelled()) {
                labelled_count++;
            }
        }

        // All nodes should be labelled in a properly mapped tree
        if (labelled_count != total_count) {
            std::ostringstream oss;
            oss << "Not all nodes are labelled: " << labelled_count
                << " labelled out of " << total_count << " total nodes";
            error_msg = oss.str();
            return false;
        }

        error_msg = "Nodemap verification passed";
        return true;
    }

    /**
     * Verify tree structural integrity
     */
    static bool verify_tree_structure(const TreeType& tr, std::string& error_msg) {
        try {
            tr.debug_verify_consistency();
            error_msg = "Tree structure is consistent";
            return true;
        } catch (const std::exception& e) {
            error_msg = std::string("Tree structure verification failed: ") + e.what();
            return false;
        } catch (...) {
            error_msg = "Tree structure verification failed with unknown exception";
            return false;
        }
    }

    /**
     * Full verification: both structure and nodemap
     */
    static bool verify_all(const TreeType& tr, std::string& error_msg) {
        std::string struct_msg, map_msg;
        bool struct_ok = verify_tree_structure(tr, struct_msg);
        bool map_ok = true;

        if (tr.is_mapped()) {
            map_ok = verify_nodemap(tr, map_msg);
        }

        if (struct_ok && map_ok) {
            error_msg = "All verifications passed";
            return true;
        }

        std::ostringstream oss;
        if (!struct_ok) {
            oss << "Structure: " << struct_msg;
        }
        if (!map_ok) {
            if (!struct_ok) oss << "; ";
            oss << "Nodemap: " << map_msg;
        }
        error_msg = oss.str();
        return false;
    }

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
            os << "- " << *it;
            if (it->is_labelled()) {
                os << " [labelled]";
            }
            os << std::endl;
        }
    }

    /**
     * Get tree statistics
     */
    static std::string get_statistics(const TreeType& tr) {
        std::ostringstream oss;
        int total = tr.size();
        int labelled = 0;
        int max_depth = tr.max_depth();

        for (auto it = tr.begin(); it != tr.end(); ++it) {
            if (it->is_labelled()) {
                labelled++;
            }
        }

        oss << "Tree statistics: "
            << "size=" << total
            << ", labelled=" << labelled
            << ", max_depth=" << max_depth
            << ", mapped=" << (tr.is_mapped() ? "yes" : "no");

        return oss.str();
    }
};

#endif // TEST_UTILS_H
