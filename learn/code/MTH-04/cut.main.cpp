#include <iostream>
#include "teams.hpp"
int main() {
    int n, m;
    std::cin >> n >> m;
    std::vector<std::vector<int>> g(n);
    for (int i = 0; i < m; ++i) {
        int u, v;
        std::cin >> u >> v;
        g[u - 1].push_back(v - 1);
        g[v - 1].push_back(u - 1);
    }
    long long moves = 0;
    auto team = split_teams(g, moves);
    bool happy = moves <= m;
    int crossing = 0;
    for (int v = 0; v < n; ++v) {
        int other = 0;
        for (int u : g[v]) other += team[u] != team[v];
        crossing += other;
        happy = happy && 2 * other >= static_cast<int>(g[v].size());
    }
    happy = happy && crossing / 2 * 2 >= m;  // at least half of all friendships cross
    std::cout << (happy ? "OK" : "BAD") << '\n';
}
