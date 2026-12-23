#pragma once
#include <vector>
#include "decomp.hpp"

const long long NO = -(1LL << 60);  // "this choice is impossible"

// [region start]
// table[i][mask]: the weight of the bag vertices picked by mask, or NO if two of them are joined.
inline std::vector<std::vector<long long>> start_tables(const Graph& g, const std::vector<long long>& weight,
                                                        const Decomposition& d) {
    std::vector<std::vector<long long>> table;
    for (const auto& bag : d.bag) {
        std::vector<long long> t(1u << bag.size(), 0);
        for (int mask = 1; mask < int(t.size()); ++mask) {
            int low = __builtin_ctz(mask), rest = mask & (mask - 1);
            bool clash = t[rest] == NO;
            for (int j = 0; j < int(bag.size()); ++j)
                if ((rest >> j & 1) && g.joined(bag[low], bag[j])) clash = true;  // real edges only
            t[mask] = clash ? NO : t[rest] + weight[bag[low]];
        }
        table.push_back(t);
    }
    return table;
}
// [endregion]
