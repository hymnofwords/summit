#include <iostream>
#include <numeric>
#include <utility>
#include <vector>
// Try every set of n-1 edges of the complete graph.
int main() {
    int n, k;
    long long m;
    std::cin >> n >> k >> m;
    std::vector<std::pair<int, int>> need(k), all;
    for (auto& [u, v] : need) std::cin >> u >> v;
    for (int u = 1; u <= n; ++u)
        for (int v = u + 1; v <= n; ++v) all.push_back({u, v});
    int e = static_cast<int>(all.size());
    long long count = 0;
    for (int mask = 0; mask < (1 << e); ++mask) {
        std::vector<int> root(n + 1);
        std::iota(root.begin(), root.end(), 0);
        auto find = [&](int v) {
            while (root[v] != v) v = root[v];
            return v;
        };
        int used = 0;
        bool ok = true;
        std::vector<std::vector<bool>> has(n + 1, std::vector<bool>(n + 1, false));
        for (int i = 0; i < e; ++i)
            if ((mask >> i) & 1) {
                auto [u, v] = all[i];
                has[u][v] = has[v][u] = true;
                ++used;
                if (find(u) == find(v)) ok = false;
                root[find(u)] = find(v);
            }
        for (auto [u, v] : need) ok = ok && has[u][v];
        count += ok && used == n - 1;
    }
    std::cout << count % m << '\n';
}
