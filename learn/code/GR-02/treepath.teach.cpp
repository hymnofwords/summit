// Path between two nodes of a tree, teaching version: parent links and depths from one breadth-first search.
// Input: n q, then n - 1 tree edges a b, then q questions u v.
// Output: for every question the nodes on the way from u to v, in order, separated by spaces.
#include <algorithm>
#include <iostream>
#include <vector>
// [region solve]
std::vector<int> parent, depth;

void rootAt(const std::vector<std::vector<int>>& adj, int root) {
    parent.assign(adj.size(), 0);
    depth.assign(adj.size(), 0);
    std::vector<int> queue = {root};
    parent[root] = root;
    for (size_t head = 0; head < queue.size(); ++head) {
        int v = queue[head];
        for (int w : adj[v])
            if (parent[w] == 0) { parent[w] = v; depth[w] = depth[v] + 1; queue.push_back(w); }
    }
}

std::vector<int> pathBetween(int u, int v) {
    std::vector<int> left, right;                 // left climbs from u, right climbs from v
    while (u != v) {
        if (depth[u] >= depth[v]) { left.push_back(u); u = parent[u]; }
        else { right.push_back(v); v = parent[v]; }
    }
    left.push_back(u);                            // u == v is the meeting node
    std::reverse(right.begin(), right.end());
    left.insert(left.end(), right.begin(), right.end());
    return left;
}
// [endregion]

int main() {
    int n, q;
    std::cin >> n >> q;
    std::vector<std::vector<int>> adj(n + 1);
    for (int i = 0; i < n - 1; ++i) {
        int a, b;
        std::cin >> a >> b;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }
    rootAt(adj, 1);
    while (q--) {
        int u, v;
        std::cin >> u >> v;
        std::vector<int> path = pathBetween(u, v);
        for (size_t i = 0; i < path.size(); ++i) std::cout << path[i] << (i + 1 < path.size() ? " " : "\n");
    }
}
