#pragma once
#include <vector>
#include "acl_lazy.hpp"

// Range add, range sum with the AtCoder Library. ACL ranges are half-open: [l, r).
// [region acl]
struct Block { long long sum; long long len; };

inline Block op(Block a, Block b) { return {a.sum + b.sum, a.len + b.len}; }
inline Block e() { return {0, 0}; }
inline Block mapping(long long add, Block x) { return {x.sum + add * x.len, x.len}; }
inline long long composition(long long newer, long long older) { return newer + older; }
inline long long id() { return 0; }

using AclSumTree = atcoder::lazy_segtree<Block, op, e, long long, mapping, composition, id>;

inline AclSumTree make_tree(const std::vector<long long>& values) {
    std::vector<Block> leaves;
    for (long long x : values) leaves.push_back({x, 1});  // every leaf has length 1
    return AclSumTree(leaves);
}
// [endregion]

// How many days from `start` can be paid for, when every cost is non-negative.
// [region afford]
inline int days_affordable(AclSumTree& tree, int start, long long budget) {
    // max_right returns the half-open end of the longest affordable stretch.
    // It is not const: the search pushes waiting notes down as it goes.
    int end = tree.max_right(start, [budget](Block b) { return b.sum <= budget; });
    return end - start;
}
// [endregion]
