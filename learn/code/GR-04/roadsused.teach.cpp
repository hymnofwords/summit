// Roads on some cheapest route, teaching version: two Dijkstra runs and one test per road.
// Input: n m, then m two-way roads u v w. Output: how many roads lie on at least one cheapest route from 1 to n
// (0 if town n cannot be reached).
#include <array>
#include <iostream>
#include <queue>
#include <vector>
struct Road { int to; long long len; };
using Graph = std::vector<std::vector<Road>>;
const long long INF = 4e18;

std::vector<long long> dijkstra(const Graph& adj, int source) {
    std::vector<long long> dist(adj.size(), INF);
    std::priority_queue<std::pair<long long, int>, std::vector<std::pair<long long, int>>, std::greater<>> heap;
    dist[source] = 0;
    heap.push({0, source});
    while (!heap.empty()) {
        auto [d, v] = heap.top();
        heap.pop();
        if (d > dist[v]) continue;
        for (Road r : adj[v])
            if (d + r.len < dist[r.to]) {
                dist[r.to] = d + r.len;
                heap.push({dist[r.to], r.to});
            }
    }
    return dist;
}

// [region solve]
// A road (u, v, w) lies on a cheapest route exactly when going 1 -> u, along the road, then v -> n costs the cheapest total.
int roadsOnCheapestRoutes(const Graph& adj, const std::vector<std::array<long long, 3>>& roads, int n) {
    std::vector<long long> fromStart = dijkstra(adj, 1), fromGoal = dijkstra(adj, n);
    long long best = fromStart[n];
    if (best == INF) return 0;
    int count = 0;
    for (auto [u, v, w] : roads) {
        bool forward = fromStart[u] < INF && fromGoal[v] < INF && fromStart[u] + w + fromGoal[v] == best;
        bool backward = fromStart[v] < INF && fromGoal[u] < INF && fromStart[v] + w + fromGoal[u] == best;
        if (forward || backward) ++count;
    }
    return count;
}
// [endregion]

int main() {
    int n, m;
    std::cin >> n >> m;
    Graph adj(n + 1);
    std::vector<std::array<long long, 3>> roads;
    for (int i = 0; i < m; ++i) {
        int u, v;
        long long w;
        std::cin >> u >> v >> w;
        adj[u].push_back({v, w});
        adj[v].push_back({u, w});
        roads.push_back({u, v, w});
    }
    std::cout << roadsOnCheapestRoutes(adj, roads, n) << "\n";
}
