// Change one thing: count the independent sets instead of finding the heaviest one.
#include <iostream>
#include <vector>
#include "main.hpp"
#include "table.hpp"

const long long MOD = 1000000007;

// [region count]
long long count_sets(const Graph& g, const Decomposition& d) {
    std::vector<std::vector<long long>> ways;
    for (const auto& t : start_tables(g, std::vector<long long>(g.size(), 1), d)) {
        ways.emplace_back();
        for (long long x : t) ways.back().push_back(x == NO ? 0 : 1);
    }
    long long total = 1;
    for (int i = 0; i < int(d.bag.size()); ++i) {
        int p = d.parent[i];
        if (p < 0) {
            long long sum = 0;
            for (long long x : ways[i]) sum = (sum + x) % MOD;
            total = total * sum % MOD;  // separate trees choose independently
            continue;
        }
        const auto &child = d.bag[i], &up = d.bag[p];
        std::vector<int> place(child.size(), -1);
        int shared = 0;
        for (int a = 0; a < int(child.size()); ++a)
            for (int b = 0; b < int(up.size()); ++b)
                if (child[a] == up[b]) place[a] = b, shared |= 1 << b;
        std::vector<long long> pile(ways[p].size(), 0);
        for (int down = 0; down < int(ways[i].size()); ++down) {
            int key = 0;
            for (int a = 0; a < int(child.size()); ++a)
                if (place[a] >= 0 && (down >> a & 1)) key |= 1 << place[a];
            pile[key] = (pile[key] + ways[i][down]) % MOD;  // add, where we took the max
        }
        for (int mask = 0; mask < int(ways[p].size()); ++mask)
            ways[p][mask] = ways[p][mask] * pile[mask & shared] % MOD;  // multiply, where we added
    }
    return total;
}
// [endregion]

int main() {
    Input in = read_input();
    std::cout << count_sets(in.g, from_order(in.g, min_degree_order(in.g))) << '\n';
}
