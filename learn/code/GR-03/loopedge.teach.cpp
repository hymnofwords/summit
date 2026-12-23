// The cable that closes a loop, teaching version: print the loop made by the first cable that joins two rooms already connected.
// Input: n m, then m cables a b laid one after another (a may equal b; the same pair may repeat).
// Output: -1 if no cable ever closes a loop. Otherwise two lines: the number k of rooms on the loop, then those rooms in order,
// starting at a and following the existing cables to b (the new cable joins b back to a).
#include <iostream>
#include <vector>
// [region solve]
// The route from `from` to `to` through the cables laid so far, or an empty list if the rooms are not connected yet.
std::vector<int> routeThroughCables(const std::vector<std::vector<int>>& adj, int from, int to) {
    std::vector<int> parent(adj.size(), 0), queue = {from};
    parent[from] = from;                                      // the start is its own parent; 0 means "not reached"
    for (size_t head = 0; head < queue.size(); ++head)
        for (int w : adj[queue[head]])
            if (parent[w] == 0) { parent[w] = queue[head]; queue.push_back(w); }
    if (parent[to] == 0) return {};
    std::vector<int> route;
    for (int v = to; v != from; v = parent[v]) route.push_back(v);   // walk back from the end to the start ...
    route.push_back(from);
    return std::vector<int>(route.rbegin(), route.rend());           // ... and turn the list round
}
// [endregion]

int main() {
    int n, m;
    std::cin >> n >> m;
    std::vector<std::vector<int>> adj(n + 1);
    for (int i = 0; i < m; ++i) {
        int a, b;
        std::cin >> a >> b;
        std::vector<int> route = routeThroughCables(adj, a, b);
        if (!route.empty()) {                                 // a and b were already connected: the new cable closes a loop
            std::cout << route.size() << "\n";
            for (size_t j = 0; j < route.size(); ++j) std::cout << route[j] << (j + 1 < route.size() ? " " : "\n");
            return 0;
        }
        adj[a].push_back(b);
        adj[b].push_back(a);
    }
    std::cout << -1 << "\n";
}
