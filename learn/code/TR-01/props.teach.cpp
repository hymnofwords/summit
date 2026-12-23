// Is it a tree? Teaching version: a tree is connected and has exactly n - 1 edges.
// Input: n m, then m edges a b (loops and repeated pairs may appear). Output: YES if the graph is a tree, otherwise NO.
#include <iostream>
#include <vector>
// [region solve]
bool isTree(int n, const std::vector<std::pair<int, int>>& edges) {
    if ((int)edges.size() != n - 1) return false;          // a tree on n nodes has exactly n - 1 edges
    std::vector<std::vector<int>> adj(n + 1);
    for (auto [a, b] : edges) { adj[a].push_back(b); adj[b].push_back(a); }
    std::vector<char> seen(n + 1, 0);
    std::vector<int> stack = {1};
    seen[1] = 1;
    int reached = 0;
    while (!stack.empty()) {
        int v = stack.back();
        stack.pop_back();
        ++reached;
        for (int w : adj[v])
            if (!seen[w]) { seen[w] = 1; stack.push_back(w); }
    }
    return reached == n;                                    // n - 1 edges and connected: no room left for a cycle
}
// [endregion]

int main() {
    int n, m;
    std::cin >> n >> m;
    std::vector<std::pair<int, int>> edges(m);
    for (auto& e : edges) std::cin >> e.first >> e.second;
    std::cout << (isTree(n, edges) ? "YES" : "NO") << "\n";
}
