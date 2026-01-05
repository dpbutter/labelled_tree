# CLAUDE.md

This file provides guidance to Claude Code (claude.ai/code) when working with code in this repository.

## Overview

This repository contains a modified version of the `tree.hh` library - a header-only C++ library that provides an STL-like container class for n-ary trees. The key modification is the addition of **labelled tree** and **node mapping** capabilities.

**Original library**: [kpeeters/tree.hh](http://github.com/kpeeters/tree.hh/)
**License**: GNU General Public License version 3
**Author**: Kasper Peeters

## Core Architecture

### Base Tree Structure

The library implements a templated tree container (`tree<T, Allocator>`) with:

- **Node structure** (`tree_node_<T>`): Each node contains:
  - Pointers to: parent, first_child, last_child, prev_sibling, next_sibling
  - Data of type T
  - Label support (if T provides `label()` and `is_labelled()` methods)

- **Iterator types**:
  - `pre_order_iterator` (default iterator): depth-first, node before children
  - `post_order_iterator`: depth-first, children before node
  - `breadth_first_queued_iterator`: breadth-first using a queue
  - `fixed_depth_iterator`: traverse nodes at a specific depth
  - `sibling_iterator`: traverse only siblings
  - `leaf_iterator`: traverse only leaf nodes

### Labelled Tree Extension

This modified version adds support for **labelled nodes** and efficient node lookup:

#### Type Traits for Label Detection

The library uses compile-time type detection to support both labelled and unlabelled data types:

- `has_label<T>`: Detects if type T has a `label()` method
- `label_type<T>`: Extracts the return type of `label()`, defaults to `size_t`
- `label_t<T>`: Convenience alias for the label type

Data types stored in the tree can optionally provide:
```cpp
bool is_labelled() const;  // Whether this node has been labelled
label_t<T> label() const;  // Return the node's label
```

#### SubtreeLabeller

`SubtreeLabeller<T>` is an abstract interface for labelling strategy:

```cpp
template <class T>
class SubtreeLabeller {
    virtual label_t<T> get_label(tree_node_<T>* n) const = 0;
    virtual label_t<T> label(tree_node_<T>* n) = 0;
};
```

Users must provide a concrete implementation to define how nodes should be labelled.

#### Nodemap

`Nodemap<T, Allocator>` provides efficient lookup of tree nodes by label:

**Data structure**: A map where:
- **Key**: Node label (type `label_t<T>`, typically `size_t`)
- **Value**: Vector of sets, indexed by depth in the tree
  - `map[label][depth]` = set of node pointers with that label at that depth

**Example**: For tree `A->B, A->C`:
```
map['A'] = [set(A_ptr)]
map['B'] = [set(), set(B_ptr)]
map['C'] = [set(), set(C_ptr)]
```

**Key methods**:
- `build()`: Build or rebuild the entire nodemap from the tree
- `map_node(node, depth, relabel)`: Add a single node to the map
- `map_subtree(iterator, relabel)`: Add an entire subtree to the map
- `unmap_node(node, depth)`: Remove a node from the map
- `unmap_subtree(iterator)`: Remove an entire subtree from the map
- `remap_ancestors(node)`: Relabel and remap all ancestors of a node
- `cleanup()`: Remove stale entries from the map

**Usage pattern**:
```cpp
tree<MyType> tr;
MySubtreeLabeller labeller;  // User-provided implementation
tr.map_on(&labeller);        // Enable nodemap with labeller
// ... tree operations ...
tr.map_off();                // Disable nodemap and free memory
```

## Working with This Codebase

### File Structure

- `tree.hh` (4009 lines): Single header file containing all implementation

### Key Design Patterns

1. **Header-only library**: All implementations are in `tree.hh`

2. **Template metaprogramming**: Uses SFINAE and `if constexpr` to support both labelled and unlabelled types transparently

3. **Iterator-based API**: Follows STL conventions for navigation and manipulation

4. **Lazy relabelling**: Nodes can be relabelled on-demand when added to the nodemap (controlled by `relabel` parameter)

5. **Depth-aware storage**: Nodemap stores nodes in depth-indexed vectors, allowing efficient lookup by both label and depth

### Important Considerations

- The library uses **raw pointers** for tree navigation (parent, child, sibling pointers)
- **Memory management**: Tree owns all nodes, uses allocator for node allocation
- **Nodemap ownership**: Owned by `unique_ptr` in the tree, cannot be copied/moved independently
- **Custom copy/move constructors**: Nodemap has special constructors that take the new tree pointer
- **Post-order traversal**: Used internally for subtree operations (e.g., `map_subtree` uses `post_order_iterator`)

### Modifying Tree Operations

When modifying tree structure operations:
1. Check if the tree `is_mapped()`
2. Update the nodemap by calling appropriate map/unmap methods
3. Consider whether ancestors need relabelling (call `remap_ancestors()` if needed)

Example pattern found in the code:
```cpp
// Some commented-out examples show the pattern:
// if (is_mapped()) nodemap->unmap_subtree(first);
// if (is_mapped()) nodemap->map_subtree(first);
```

Note: Many tree operations have commented-out nodemap updates, suggesting nodemap integration may be incomplete or optional.
