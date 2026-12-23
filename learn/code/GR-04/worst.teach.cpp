// Lightest worst toll, teaching version: Dijkstra where a route is scored by its largest toll instead of the sum.
// Input: n m, then m two-way roads u v w (a toll). Output: the smallest possible value of the largest toll on a route
// from 1 to n (0 when n = 1), or -1 if there is no route.
#include <iostream>
#include <queue>
#include <vector>
// [region solve]
struct Road { int to; long long toll; };

long long lightestWorstToll(const std::vector<std::vector<Road>>& adj, int source, int target) {
    const long long INF = 4e18;
    std::vector<long long> worst(adj.size(), INF);                 // worst[v] = smallest possible "largest toll" on a route to v
    std::priority_queue<std::pair<long long, int>, std::vector<std::pair<long long, int>>, std::greater<>> heap;
    worst[source] = 0;
    heap.push({0, source});
    while (!heap.empty()) {
        auto [d, v] = heap.top();
        heap.pop();
        if (d > worst[v]) continue;
        for (Road r : adj[v]) {
            long long score = std::max(d, r.toll);                 // the only change: max instead of +
            if (score < worst[r.to]) {
                worst[r.to] = score;
                heap.push({score, r.to});
            }
        }
    }
    return worst[target] == INF ? -1 : worst[target];
}
// [endregion]

int main() {
    int n, m;
    std::cin >> n >> m;
    std::vector<std::vector<Road>> adj(n + 1);
    for (int i = 0; i < m; ++i) {
        int u, v;
        long long w;
        std::cin >> u >> v >> w;
        adj[u].push_back({v, w});
        adj[v].push_back({u, w});
    }
    std::cout << lightestWorstToll(adj, 1, n) << "\n";
}
