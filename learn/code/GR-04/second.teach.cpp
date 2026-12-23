// Second-best price, teaching version: Dijkstra that keeps the two smallest distinct distances of every node.
// Input: n m, then m two-way roads u v w. A trip may use a road several times.
// Output: the second smallest total price (strictly more than the cheapest) of any trip from 1 to n, or -1 if none exists.
#include <iostream>
#include <queue>
#include <vector>
// [region solve]
struct Road { int to; long long len; };

long long secondBest(const std::vector<std::vector<Road>>& adj, int source, int target) {
    const long long INF = 4e18;
    int n = adj.size() - 1;
    std::vector<long long> first(n + 1, INF), second(n + 1, INF);   // two smallest distinct trip prices to each node
    using Entry = std::pair<long long, int>;
    std::priority_queue<Entry, std::vector<Entry>, std::greater<Entry>> heap;
    first[source] = 0;
    heap.push({0, source});
    while (!heap.empty()) {
        auto [d, v] = heap.top();
        heap.pop();
        if (d != first[v] && d != second[v]) continue;            // not one of the two prices we still keep
        for (Road r : adj[v]) {
            long long nd = d + r.len;
            if (nd < first[r.to]) {                                // new best: the old best becomes the second
                second[r.to] = first[r.to];
                first[r.to] = nd;
                heap.push({nd, r.to});
            } else if (nd > first[r.to] && nd < second[r.to]) {    // strictly worse than the best, better than the second
                second[r.to] = nd;
                heap.push({nd, r.to});
            }
        }
    }
    return second[target] == INF ? -1 : second[target];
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
    std::cout << secondBest(adj, 1, n) << "\n";
}
