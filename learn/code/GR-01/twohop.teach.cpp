// Friends of friends, teaching version.
// Input: n and m (1 <= n <= 2000, 0 <= m <= 10^5), then m lines "u v" of an undirected graph with no loops and no repeated pairs.
// Output: n numbers; number v is how many other nodes are at distance exactly 2 from v:
// reachable through one middle node, but not v itself and not a direct neighbour of v.
#include <iostream>
#include <vector>

// [region solve]
std::vector<int> twoHop(int n, const std::vector<std::vector<int>>& adj) {
    std::vector<int> answer(n + 1, 0);
    for (int v = 1; v <= n; ++v) {
        std::vector<bool> blocked(n + 1, false);          // v itself and its direct neighbours
        blocked[v] = true;
        for (int w : adj[v]) blocked[w] = true;
        for (int middle : adj[v])
            for (int w : adj[middle])
                if (!blocked[w]) { blocked[w] = true; ++answer[v]; }       // each such node is counted once
    }
    return answer;
}
// [endregion]

int main() {
    int n, m;
    std::cin >> n >> m;
    std::vector<std::vector<int>> adj(n + 1);
    for (int i = 0; i < m; ++i) {
        int u, v;
        std::cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    std::vector<int> answer = twoHop(n, adj);
    for (int v = 1; v <= n; ++v) std::cout << answer[v] << (v < n ? " " : "\n");
}
