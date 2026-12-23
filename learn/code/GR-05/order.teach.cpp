// Order of joining, teaching version: Prim with a heap, starting from town 1.
// Input: n m, then m roads a b w (two-way). Ties go to the smaller town number.
// Output: the towns in the order Prim adds them (only towns reachable from town 1 appear).
#include <iostream>
#include <queue>
#include <vector>
// [region solve]
std::vector<int> joiningOrder(int n, const std::vector<std::vector<std::pair<int, long long>>>& adj) {
    using Entry = std::pair<long long, int>;                // (cost of the link, town on the far side)
    std::priority_queue<Entry, std::vector<Entry>, std::greater<Entry>> heap;
    std::vector<bool> inside(n + 1, false);
    std::vector<int> order;
    heap.push({0, 1});
    while (!heap.empty()) {
        auto [cost, v] = heap.top();
        heap.pop();
        if (inside[v]) continue;                            // an older, dearer link to a town that already joined
        inside[v] = true;
        order.push_back(v);
        for (auto [u, w] : adj[v])
            if (!inside[u]) heap.push({w, u});
    }
    return order;
}
// [endregion]

int main() {
    int n, m;
    std::cin >> n >> m;
    std::vector<std::vector<std::pair<int, long long>>> adj(n + 1);
    for (int i = 0; i < m; ++i) {
        int a, b;
        long long w;
        std::cin >> a >> b >> w;
        adj[a].push_back({b, w});
        adj[b].push_back({a, w});
    }
    std::vector<int> order = joiningOrder(n, adj);
    for (size_t i = 0; i < order.size(); ++i) std::cout << order[i] << (i + 1 < order.size() ? ' ' : '\n');
}
