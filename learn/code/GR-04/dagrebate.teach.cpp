// Downstream trip, teaching version: shortest path in a DAG whose nodes are already in topological order.
// Input: n m, then m one-way roads a b c with a < b; c may be negative (a rebate).
// Output: the least cost from 1 to n, or -1 if n cannot be reached.
#include <iostream>
#include <vector>
// [region solve]
struct Road { int to; long long cost; };

// Every road goes from a smaller to a larger number, so 1, 2, ..., n is a topological order.
long long cheapestDownstream(const std::vector<std::vector<Road>>& adj, int source, int target) {
    const long long INF = 4e18;
    std::vector<long long> dist(adj.size(), INF);
    dist[source] = 0;
    for (int v = source; v <= target; ++v) {                       // when we reach v, all roads into v were handled
        if (dist[v] == INF) continue;
        for (Road r : adj[v])
            if (dist[v] + r.cost < dist[r.to]) dist[r.to] = dist[v] + r.cost;
    }
    return dist[target] == INF ? -1 : dist[target];
}
// [endregion]

int main() {
    int n, m;
    std::cin >> n >> m;
    std::vector<std::vector<Road>> adj(n + 1);
    for (int i = 0; i < m; ++i) {
        int a, b;
        long long c;
        std::cin >> a >> b >> c;
        adj[a].push_back({b, c});
    }
    std::cout << cheapestDownstream(adj, 1, n) << "\n";
}
