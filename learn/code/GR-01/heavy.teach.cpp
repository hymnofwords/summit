// Busiest road at each town, teaching version.
// Input: n and m (1 <= n <= 10^5, 0 <= m <= 2*10^5), then m lines "u v w": a road between u and v (u != v) of weight w (1 <= w <= 10^9).
// Pairs of towns may have several roads. Output: n lines "s b": s is the total weight of the roads at the town,
// b the town at the other end of its heaviest road (the smallest number if tied), or 0 if the town has no road.
#include <iostream>
#include <utility>
#include <vector>

// [region solve]
typedef long long ll;

int main() {
    int n, m;
    std::cin >> n >> m;
    std::vector<std::vector<std::pair<int, int>>> adj(n + 1);        // adj[v] holds (neighbour, weight)
    for (int i = 0; i < m; ++i) {
        int u, v, w;
        std::cin >> u >> v >> w;
        adj[u].push_back({v, w});
        adj[v].push_back({u, w});
    }
    for (int v = 1; v <= n; ++v) {
        ll total = 0;
        int bestWeight = 0, bestTown = 0;
        for (auto [to, w] : adj[v]) {
            total += w;
            if (w > bestWeight || (w == bestWeight && to < bestTown)) { bestWeight = w; bestTown = to; }
        }
        std::cout << total << " " << bestTown << "\n";
    }
}
// [endregion]
