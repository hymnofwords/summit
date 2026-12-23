// Regions of a planar road map that need not be connected.
#include <iostream>
#include <numeric>
#include <vector>

int main() {
    int n = 0, m = 0;
    std::cin >> n >> m;
    std::vector<int> boss(n);
    std::iota(boss.begin(), boss.end(), 0);
    auto find = [&](int v) {
        while (boss[v] != v) v = boss[v] = boss[boss[v]];
        return v;
    };
    int pieces = n;
    for (int i = 0; i < m; ++i) {
        int u = 0, v = 0;
        std::cin >> u >> v;
        u = find(u - 1), v = find(v - 1);
        if (u != v) boss[u] = v, --pieces;
    }
    std::cout << m - n + pieces + 1 << '\n';
}
