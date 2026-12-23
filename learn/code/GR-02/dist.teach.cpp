// Distances from the capital, teaching version: breadth-first search with a queue.
// Input: n m, then m two-way roads a b (loops and repeated roads may appear). The capital is city 1.
// Output: n numbers, the fewest roads needed to travel from city 1 to each city (-1 if there is no way).
#include <iostream>
#include <vector>
// [region solve]
std::vector<int> distances(const std::vector<std::vector<int>>& adj, int source) {
    std::vector<int> dist(adj.size(), -1);        // -1 means "not found yet"
    std::vector<int> queue = {source};
    dist[source] = 0;
    for (size_t head = 0; head < queue.size(); ++head) {
        int v = queue[head];
        for (int w : adj[v])
            if (dist[w] == -1) {                  // the first time w is reached is the shortest way
                dist[w] = dist[v] + 1;
                queue.push_back(w);
            }
    }
    return dist;
}
// [endregion]

int main() {
    int n, m;
    std::cin >> n >> m;
    std::vector<std::vector<int>> adj(n + 1);
    for (int i = 0; i < m; ++i) {
        int a, b;
        std::cin >> a >> b;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }
    std::vector<int> dist = distances(adj, 1);
    for (int v = 1; v <= n; ++v) std::cout << dist[v] << (v < n ? " " : "\n");
}
