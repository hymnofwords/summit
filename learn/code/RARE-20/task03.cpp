// Task 03: count the independent sets of a network of treewidth at most 2, or print -1.
#include <iostream>
#include <vector>
#include "graph.hpp"
#include "decomp.hpp"
#include "table.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    const long long MOD = 1000000007;
    int n = 0, m = 0;
    std::cin >> n >> m;
    Graph g = read_edges(n, m);
    std::vector<int> order;
    if (!width_two_order(g, order)) {
        std::cout << -1 << '\n';
        return 0;
    }
    Decomposition d = from_order(g, order);
    std::vector<std::vector<long long>> ways;
    for (const auto& t : start_tables(g, std::vector<long long>(n, 1), d)) {
        ways.emplace_back();
        for (long long x : t) ways.back().push_back(x == NO ? 0 : 1);
    }
    long long total = 1;
    for (int i = 0; i < n; ++i) {
        int p = d.parent[i];
        if (p < 0) {
            long long sum = 0;
            for (long long x : ways[i]) sum = (sum + x) % MOD;
            total = total * sum % MOD;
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
            pile[key] = (pile[key] + ways[i][down]) % MOD;
        }
        for (int mask = 0; mask < int(ways[p].size()); ++mask)
            ways[p][mask] = ways[p][mask] * pile[mask & shared] % MOD;
    }
    std::cout << total << '\n';
}
