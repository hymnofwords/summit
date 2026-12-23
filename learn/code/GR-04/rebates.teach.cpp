// Rebates, teaching version: SPFA (Bellman-Ford with a queue of nodes whose distance just dropped).
// Input: n m, then m one-way roads a b c; c may be negative, and the roads contain no cycle of negative total cost.
// Output: the least cost from 1 to n, or -1 if n cannot be reached.
#include <iostream>
#include <queue>
#include <vector>
// [region solve]
struct Road { int to; long long cost; };

long long cheapestWithRebates(const std::vector<std::vector<Road>>& adj, int source, int target) {
    const long long INF = 4e18;
    std::vector<long long> dist(adj.size(), INF);
    std::vector<char> waiting(adj.size(), 0);                      // is the node already in the queue?
    std::queue<int> queue;
    dist[source] = 0;
    queue.push(source);
    waiting[source] = 1;
    while (!queue.empty()) {
        int v = queue.front();
        queue.pop();
        waiting[v] = 0;
        for (Road r : adj[v])
            if (dist[v] + r.cost < dist[r.to]) {
                dist[r.to] = dist[v] + r.cost;
                if (!waiting[r.to]) {
                    waiting[r.to] = 1;
                    queue.push(r.to);
                }
            }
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
    std::cout << cheapestWithRebates(adj, 1, n) << "\n";
}
