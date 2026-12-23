#pragma once
#include <algorithm>
#include <vector>
#include "table.hpp"

// [region solve]
// Sort the child's rows into piles by what they say about the shared vertices.
inline long long best_set(const Graph& g, const std::vector<long long>& weight, const Decomposition& d) {
    auto table = start_tables(g, weight, d);
    long long total = 0;
    for (int i = 0; i < int(d.bag.size()); ++i) {
        int p = d.parent[i];
        if (p < 0) {
            total += *std::max_element(table[i].begin(), table[i].end());
            continue;
        }
        const auto &child = d.bag[i], &up = d.bag[p];
        std::vector<int> place(child.size(), -1);  // bit of child[a] in the parent's mask
        int shared = 0;
        for (int a = 0; a < int(child.size()); ++a)
            for (int b = 0; b < int(up.size()); ++b)
                if (child[a] == up[b]) place[a] = b, shared |= 1 << b;
        std::vector<long long> pile(table[p].size(), NO);
        for (int down = 0; down < int(table[i].size()); ++down) {
            if (table[i][down] == NO) continue;
            int key = 0;
            long long own = table[i][down];
            for (int a = 0; a < int(child.size()); ++a)
                if (place[a] >= 0 && (down >> a & 1)) key |= 1 << place[a], own -= weight[child[a]];
            pile[key] = std::max(pile[key], own);  // only what this subtree adds
        }
        for (int mask = 0; mask < int(table[p].size()); ++mask)
            if (table[p][mask] != NO) table[p][mask] += pile[mask & shared];
    }
    return total;
}
// [endregion]
