#pragma once
#include <algorithm>
#include <vector>
#include "table.hpp"

// [region solve]
// Every child row is compared with every parent row.
inline long long best_set_slow(const Graph& g, const std::vector<long long>& weight, const Decomposition& d) {
    auto table = start_tables(g, weight, d);
    long long total = 0;
    for (int i = 0; i < int(d.bag.size()); ++i) {  // children come before their parents
        int p = d.parent[i];
        if (p < 0) {
            total += *std::max_element(table[i].begin(), table[i].end());
            continue;
        }
        for (int up = 0; up < int(table[p].size()); ++up) {
            if (table[p][up] == NO) continue;
            long long best = NO;
            for (int down = 0; down < int(table[i].size()); ++down) {
                if (table[i][down] == NO) continue;
                bool agree = true;
                long long twice = 0;  // weight already counted by the parent
                for (int a = 0; a < int(d.bag[i].size()); ++a)
                    for (int b = 0; b < int(d.bag[p].size()); ++b) {
                        if (d.bag[i][a] != d.bag[p][b]) continue;
                        if ((down >> a & 1) != (up >> b & 1)) agree = false;
                        else if (up >> b & 1) twice += weight[d.bag[p][b]];
                    }
                if (agree) best = std::max(best, table[i][down] - twice);
            }
            table[p][up] += best;
        }
    }
    return total;
}
// [endregion]
