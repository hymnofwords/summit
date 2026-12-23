#include <bits/stdc++.h>
using namespace std;
// Subtree sizes by walking the visiting order backwards: each node adds its finished size to its parent.
int main() {
    int n = 8;
    vector<pair<int, int>> e = {{1, 2}, {1, 3}, {1, 4}, {2, 5}, {2, 6}, {4, 7}, {7, 8}};
    vector<vector<int>> adj(n + 1);
    for (auto [a, b] : e) { adj[a].push_back(b); adj[b].push_back(a); }
    vector<int> parent(n + 1, 0), depth(n + 1, 0), order, stack = {1};
    while (!stack.empty()) { int v = stack.back(); stack.pop_back(); order.push_back(v);
        for (int w : adj[v]) if (w != parent[v]) { parent[w] = v; depth[w] = depth[v] + 1; stack.push_back(w); } }
    printf("edges: 1-2, 1-3, 1-4, 2-5, 2-6, 4-7, 7-8\n\nPass 1, visiting order: ");
    for (int v : order) printf("%d ", v);
    printf("\ndepths in node order 1..8: "); for (int v = 1; v <= n; ++v) printf("%d ", depth[v]);
    printf("\n\nPass 2, from the back of the order:\n\n| node taken | adds its size to | sizes of 1..8 afterwards |\n|---:|:---|:---|\n");
    vector<long long> size(n + 1, 1);
    for (int i = n - 1; i > 0; --i) {
        int v = order[i]; size[parent[v]] += size[v];
        string s; for (int u = 1; u <= n; ++u) s += (u > 1 ? " " : "") + to_string(size[u]);
        printf("| %d | parent %d | %s |\n", v, parent[v], s.c_str());
    }
    long long sizeSum = 0, depthSum = 0; for (int v = 1; v <= n; ++v) { sizeSum += size[v]; depthSum += depth[v] + 1; }
    printf("\nSum of sizes = %lld. Sum of (depth + 1) = %lld. Each node is counted once for every ancestor it has, itself included.\n", sizeSum, depthSum);
}
