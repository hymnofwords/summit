// Free and paid ferries, teaching version: 0-1 breadth-first search on a directed graph.
// Input: n m, then m one-way ferries a b c where c is 0 (free) or 1 (costs one coin).
// Output: the fewest coins needed to travel from island 1 to island n, or -1 if there is no way.
#include <deque>
#include <iostream>
#include <vector>
// [region solve]
struct Ferry { int to, cost; };

long long fewestCoins(const std::vector<std::vector<Ferry>>& adj, int source, int target) {
    const long long INF = 1e18;
    std::vector<long long> dist(adj.size(), INF);
    std::deque<int> dq = {source};
    dist[source] = 0;
    while (!dq.empty()) {
        int v = dq.front();
        dq.pop_front();
        for (Ferry f : adj[v])
            if (dist[v] + f.cost < dist[f.to]) {
                dist[f.to] = dist[v] + f.cost;
                if (f.cost == 0) dq.push_front(f.to);
                else dq.push_back(f.to);
            }
    }
    return dist[target] == INF ? -1 : dist[target];
}
// [endregion]

int main() {
    int n, m;
    std::cin >> n >> m;
    std::vector<std::vector<Ferry>> adj(n + 1);
    for (int i = 0; i < m; ++i) {
        int a, b, c;
        std::cin >> a >> b >> c;
        adj[a].push_back({b, c});
    }
    std::cout << fewestCoins(adj, 1, n) << "\n";
}
