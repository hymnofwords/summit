#include <iostream>
#include "dagio.hpp"
#include "reach.hpp"
// Each query s t u: is there a route from s to t that passes through u?
int main() {
    int n, m, q;
    std::cin >> n >> m >> q;
    std::vector<std::vector<int>> adj(n);
    for (int i = 0; i < m; ++i) {
        int u, v;
        std::cin >> u >> v;
        adj[u - 1].push_back(v - 1);
    }
    std::vector<std::pair<int, int>> asks;
    for (int i = 0; i < q; ++i) {
        int s, t, u;
        std::cin >> s >> t >> u;
        asks.push_back({s - 1, u - 1});
        asks.push_back({u - 1, t - 1});
    }
    std::vector<char> yes = reach_pairs(adj, asks);
    int count = 0;
    for (int i = 0; i < q; ++i) count += yes[2 * i] && yes[2 * i + 1];
    std::cout << count << '\n';
}
