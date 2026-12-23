#include <iostream>
#include "gomory_hu.hpp"
#include "read.hpp"

// [region classes]
// Groups in which every pair needs at least k to be separated.
int strong_groups(const CutTree& tree, long long k) {
    int n = (int)tree.parent.size(), groups = n;
    for (int v = 1; v < n; ++v)
        if (tree.value[v] >= k) --groups;  // each kept edge joins two groups of a forest
    return groups;
}
// [endregion]

int main() {
    Input in = read_network();
    std::cout << strong_groups(gomory_hu(in.n, in.edges), 4) << '\n';
}
