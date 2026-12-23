#include <bits/stdc++.h>
using namespace std;
// Sum of all distances by edges: each edge is crossed by size * (n - size) pairs. Compared with listing every pair.
int main() {
    int n = 7;
    vector<pair<int, int>> e = {{1, 2}, {1, 3}, {2, 4}, {2, 5}, {3, 6}, {6, 7}};
    vector<vector<int>> adj(n + 1);
    for (auto [a, b] : e) { adj[a].push_back(b); adj[b].push_back(a); }
    vector<int> parent(n + 1, 0), order, stack = {1};
    vector<long long> size(n + 1, 1);
    while (!stack.empty()) { int v = stack.back(); stack.pop_back(); order.push_back(v);
        for (int w : adj[v]) if (w != parent[v]) { parent[w] = v; stack.push_back(w); } }
    for (int i = n - 1; i > 0; --i) size[parent[order[i]]] += size[order[i]];
    printf("edges: 1-2, 1-3, 2-4, 2-5, 3-6, 6-7\n\n| edge (v above) | nodes below | nodes on the other side | pairs that cross it |\n|:---|---:|---:|---:|\n");
    long long total = 0;
    for (int v = 2; v <= n; ++v) { printf("| %d-%d | %lld | %lld | %lld |\n", parent[v], v, size[v], n - size[v], size[v] * (n - size[v])); total += size[v] * (n - size[v]); }
    // check by listing all pairs with a simple breadth-first search from each node
    long long check = 0;
    for (int s = 1; s <= n; ++s) { vector<int> d(n + 1, -1), q = {s}; d[s] = 0;
        for (size_t h = 0; h < q.size(); ++h) for (int w : adj[q[h]]) if (d[w] < 0) { d[w] = d[q[h]] + 1; q.push_back(w); }
        for (int t = s + 1; t <= n; ++t) check += d[t]; }
    printf("\nSum over edges: %lld. Sum over all %d pairs by direct search: %lld.\n", total, n * (n - 1) / 2, check);
}
