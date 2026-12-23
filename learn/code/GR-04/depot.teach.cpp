// Farthest town, teaching version: Dijkstra's algorithm with a priority queue.
// Input: n m, then m two-way roads u v w (length w).
// Output: the largest cheapest distance from town 1 over all towns that can be reached, and how many towns cannot be reached.
#include <iostream>
#include <queue>
#include <vector>
// [region solve]
struct Road { int to; long long len; };

// Cheapest distance from `source` to every node; unreachable nodes keep INF.
std::vector<long long> dijkstra(const std::vector<std::vector<Road>>& adj, int source) {
    const long long INF = 4e18;
    std::vector<long long> dist(adj.size(), INF);
    using Entry = std::pair<long long, int>;                       // (distance when pushed, node)
    std::priority_queue<Entry, std::vector<Entry>, std::greater<Entry>> heap;
    dist[source] = 0;
    heap.push({0, source});
    while (!heap.empty()) {
        auto [d, v] = heap.top();
        heap.pop();
        if (d > dist[v]) continue;                                 // stale entry: a better one was already handled
        for (Road r : adj[v])
            if (d + r.len < dist[r.to]) {
                dist[r.to] = d + r.len;
                heap.push({dist[r.to], r.to});
            }
    }
    return dist;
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
    std::vector<long long> dist = dijkstra(adj, 1);
    long long farthest = 0;
    int lost = 0;
    for (int v = 1; v <= n; ++v) {
        if (dist[v] == (long long)4e18) ++lost;
        else farthest = std::max(farthest, dist[v]);
    }
    std::cout << farthest << " " << lost << "\n";
}
