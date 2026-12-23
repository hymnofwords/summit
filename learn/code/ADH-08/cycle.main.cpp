#include <iostream>
#include <set>
#include "cycle.hpp"
int main() {
    int n, m, k;
    std::cin >> n >> m >> k;
    std::vector<std::vector<int>> g(n);
    std::set<std::pair<int, int>> edges;
    for (int i = 0; i < m; ++i) {
        int u, v;
        std::cin >> u >> v;
        --u; --v;
        g[u].push_back(v);
        g[v].push_back(u);
        edges.insert({u, v});
        edges.insert({v, u});
    }
    auto c = long_cycle(g, k);
    bool good = static_cast<int>(c.size()) >= k + 1 && std::set<int>(c.begin(), c.end()).size() == c.size();
    for (std::size_t i = 0; good && i < c.size(); ++i) good = edges.count({c[i], c[(i + 1) % c.size()]}) > 0;
    std::cout << (good ? "OK" : "BROKEN") << '\n';
}
