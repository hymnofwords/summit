#include <iostream>
#include "merge.hpp"
int main() {
    int n, colours;
    std::cin >> n >> colours;
    std::vector<int> colour(n);
    for (auto& c : colour) std::cin >> c;
    std::vector<std::vector<int>> adj(n);
    for (int i = 1; i < n; ++i) {
        int u, v;
        std::cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    for (auto a : subtreeColours(colour, adj, colours)) std::cout << a.colour << ' ' << a.count << ' ' << a.kinds << '\n';
}
