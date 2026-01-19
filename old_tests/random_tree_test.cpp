#include "tree.hh"
#include "string_data.h"
#include "string_labeller.h"
#include "test_utils.h"
#include <iostream>
#include <random>
#include <vector>
#include <algorithm>
#include <chrono>

/**
 * Random tree stress test generator.
 * Creates random trees with repeated string labels and performs
 * random operations while verifying nodemap consistency.
 */
class RandomTreeTester {
    using TreeType = tree<StringData>;
    using IterType = TreeType::pre_order_iterator;

    std::mt19937 gen;
    std::vector<std::string> label_pool;
    StringLabeller labeller;
    int operation_count;
    int verification_failures;

public:
    RandomTreeTester(unsigned seed = std::random_device{}())
        : gen(seed), operation_count(0), verification_failures(0) {
        // Create a pool of strings with intentional repetition
        label_pool = {
            "alpha", "beta", "gamma", "delta", "epsilon",
            "zeta", "eta", "theta", "iota", "kappa",
            "alpha", "beta", "gamma",  // Repeats
            "delta", "epsilon", "zeta"
        };
    }

    std::string random_label() {
        std::uniform_int_distribution<> dis(0, label_pool.size() - 1);
        return label_pool[dis(gen)];
    }

    IterType random_node(TreeType& tr) {
        if (tr.empty()) {
            return tr.end();
        }

        std::vector<IterType> nodes;
        for (auto it = tr.begin(); it != tr.end(); ++it) {
            nodes.push_back(it);
        }

        if (nodes.empty()) {
            return tr.end();
        }

        std::uniform_int_distribution<> dis(0, nodes.size() - 1);
        return nodes[dis(gen)];
    }

    bool verify_tree(TreeType& tr, const std::string& operation) {
        std::string error_msg;
        bool ok = MapVerifier::verify_all(tr, error_msg);

        if (!ok) {
            std::cerr << "VERIFICATION FAILED after " << operation << std::endl;
            std::cerr << "  Error: " << error_msg << std::endl;
            std::cerr << "  Tree state:" << std::endl;
            MapVerifier::print_tree(tr, std::cerr);
            std::cerr << "  " << MapVerifier::get_statistics(tr) << std::endl;
            verification_failures++;
        }

        return ok;
    }

    void random_insert(TreeType& tr) {
        if (tr.empty()) {
            tr.set_head(StringData(random_label()));
            verify_tree(tr, "set_head");
            operation_count++;
            return;
        }

        auto node = random_node(tr);
        if (node == tr.end()) return;

        std::uniform_int_distribution<> op_dis(0, 3);
        int op = op_dis(gen);

        switch (op) {
            case 0:
                tr.append_child(node, StringData(random_label()));
                verify_tree(tr, "append_child");
                break;
            case 1:
                tr.prepend_child(node, StringData(random_label()));
                verify_tree(tr, "prepend_child");
                break;
            case 2:
                if (node != tr.begin()) {
                    tr.insert(node, StringData(random_label()));
                    verify_tree(tr, "insert");
                }
                break;
            case 3:
                tr.insert_after(node, StringData(random_label()));
                verify_tree(tr, "insert_after");
                break;
        }
        operation_count++;
    }

    void random_erase(TreeType& tr) {
        if (tr.empty() || tr.size() <= 1) return;

        auto node = random_node(tr);
        if (node == tr.end() || node == tr.begin()) return;

        std::uniform_int_distribution<> op_dis(0, 2);
        int op = op_dis(gen);

        switch (op) {
            case 0:
                tr.erase(node);
                verify_tree(tr, "erase");
                break;
            case 1:
                if (tr.number_of_children(node) > 0) {
                    tr.erase_children(node);
                    verify_tree(tr, "erase_children");
                }
                break;
            case 2: {
                // Erase a random child
                if (tr.number_of_children(node) > 0) {
                    auto child = tr.begin(node);
                    tr.erase(child);
                    verify_tree(tr, "erase_child");
                }
                break;
            }
        }
        operation_count++;
    }

    void random_move(TreeType& tr) {
        if (tr.size() <= 2) return;

        auto source = random_node(tr);
        auto target = random_node(tr);

        if (source == tr.end() || target == tr.end() ||
            source == tr.begin() || source == target) {
            return;
        }

        // Make sure we're not trying to move a node into its own subtree
        if (tr.is_in_subtree(target, source)) {
            return;
        }

        std::uniform_int_distribution<> op_dis(0, 2);
        int op = op_dis(gen);

        try {
            switch (op) {
                case 0:
                    tr.move_before(target, source);
                    verify_tree(tr, "move_before");
                    break;
                case 1:
                    tr.move_after(target, source);
                    verify_tree(tr, "move_after");
                    break;
                case 2:
                    tr.move_ontop(target, source);
                    verify_tree(tr, "move_ontop");
                    break;
            }
        } catch (const std::exception& e) {
            // Some moves might be invalid, that's ok
            return;
        }
        operation_count++;
    }

    void random_reparent(TreeType& tr) {
        if (tr.size() <= 2) return;

        auto target = random_node(tr);
        auto source = random_node(tr);

        if (target == tr.end() || source == tr.end() ||
            target == source || tr.number_of_children(source) == 0) {
            return;
        }

        // Avoid reparenting into own subtree
        if (tr.is_in_subtree(target, source)) {
            return;
        }

        try {
            auto child = tr.begin(source);
            TreeType::sibling_iterator begin = child;
            TreeType::sibling_iterator end = child;
            ++end;

            tr.reparent(target, begin, end);
            verify_tree(tr, "reparent");
        } catch (const std::exception& e) {
            return;
        }
        operation_count++;
    }

    void random_replace(TreeType& tr) {
        if (tr.empty()) return;

        auto node = random_node(tr);
        if (node == tr.end() || node == tr.begin()) return;

        tr.replace(node, StringData(random_label()));
        verify_tree(tr, "replace");
        operation_count++;
    }

    void random_wrap(TreeType& tr) {
        if (tr.empty()) return;

        auto node = random_node(tr);
        if (node == tr.end() || node == tr.begin()) return;

        tr.wrap(node, StringData(random_label()));
        verify_tree(tr, "wrap");
        operation_count++;
    }

    void random_flatten(TreeType& tr) {
        if (tr.empty()) return;

        auto node = random_node(tr);
        if (node == tr.end() || tr.number_of_children(node) == 0) return;

        tr.flatten(node);
        verify_tree(tr, "flatten");
        operation_count++;
    }

    void random_swap(TreeType& tr) {
        if (tr.size() <= 2) return;

        auto node1 = random_node(tr);
        auto node2 = random_node(tr);

        if (node1 == tr.end() || node2 == tr.end() || node1 == node2) {
            return;
        }

        tr.swap(node1, node2);
        verify_tree(tr, "swap");
        operation_count++;
    }

    void run_random_operations(int num_operations) {
        TreeType tr;
        tr.map_on(&labeller);

        std::cout << "Running " << num_operations << " random operations..." << std::endl;

        operation_count = 0;
        verification_failures = 0;

        auto start_time = std::chrono::high_resolution_clock::now();

        for (int i = 0; i < num_operations; ++i) {
            if (i % 100 == 0 && i > 0) {
                std::cout << "  Progress: " << i << " operations, "
                          << "tree size: " << tr.size()
                          << ", failures: " << verification_failures << std::endl;
            }

            // Choose random operation
            std::uniform_int_distribution<> op_dis(0, 8);
            int op = op_dis(gen);

            switch (op) {
                case 0:
                case 1:
                case 2:
                    random_insert(tr);
                    break;
                case 3:
                    random_erase(tr);
                    break;
                case 4:
                    random_move(tr);
                    break;
                case 5:
                    random_reparent(tr);
                    break;
                case 6:
                    random_replace(tr);
                    break;
                case 7:
                    random_wrap(tr);
                    break;
                case 8:
                    random_flatten(tr);
                    break;
            }

            // Occasionally perform a swap
            if (i % 50 == 0 && tr.size() > 2) {
                random_swap(tr);
            }
        }

        auto end_time = std::chrono::high_resolution_clock::now();
        auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end_time - start_time);

        std::cout << "\n========================================" << std::endl;
        std::cout << "RANDOM TREE TEST RESULTS" << std::endl;
        std::cout << "========================================" << std::endl;
        std::cout << "Operations completed: " << operation_count << std::endl;
        std::cout << "Verification failures: " << verification_failures << std::endl;
        std::cout << "Final tree size: " << tr.size() << std::endl;
        std::cout << "Max depth: " << tr.max_depth() << std::endl;
        std::cout << "Time elapsed: " << duration.count() << " ms" << std::endl;
        std::cout << "\nFinal tree structure:" << std::endl;
        MapVerifier::print_tree(tr);
        std::cout << "\n" << MapVerifier::get_statistics(tr) << std::endl;

        if (verification_failures == 0) {
            std::cout << "\n✓ ALL VERIFICATIONS PASSED!" << std::endl;
        } else {
            std::cout << "\n✗ SOME VERIFICATIONS FAILED!" << std::endl;
        }
    }
};

int main(int argc, char* argv[]) {
    int num_operations = 1000;
    unsigned seed = std::random_device{}();

    if (argc > 1) {
        num_operations = std::atoi(argv[1]);
    }
    if (argc > 2) {
        seed = std::atoi(argv[2]);
    }

    std::cout << "========================================" << std::endl;
    std::cout << "Random Tree Stress Test" << std::endl;
    std::cout << "========================================" << std::endl;
    std::cout << "Seed: " << seed << std::endl;
    std::cout << "Operations: " << num_operations << std::endl;
    std::cout << "========================================" << std::endl << std::endl;

    RandomTreeTester tester(seed);
    tester.run_random_operations(num_operations);

    return 0;
}
