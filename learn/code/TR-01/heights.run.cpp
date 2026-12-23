#include <bits/stdc++.h>
using namespace std;
// The same tree, different roots: height with the root at node 1, with the best root and with the worst root.
vector<int> bfs(const vector<vector<int>>& adj, int s) {
    vector<int> d(adj.size(), -1), q = {s};
    d[s] = 0;
    for (size_t h = 0; h < q.size(); ++h) for (int w : adj[q[h]]) if (d[w] < 0) { d[w] = d[q[h]] + 1; q.push_back(w); }
    return d;
}
int main() {
    const int n = 100000;
    mt19937_64 rng(11);
    struct Shape { string name; vector<pair<int, int>> edges; };
    vector<Shape> shapes;
    { Shape s{"path, node 1 at one end", {}}; for (int i = 1; i < n; ++i) s.edges.push_back({i, i + 1}); shapes.push_back(s); }
    { Shape s{"path, node 1 in the middle", {}}; // labels: 1 in the middle of the line
        vector<int> line(n); iota(line.begin(), line.end(), 1); swap(line[0], line[n / 2]);
        for (int i = 0; i + 1 < n; ++i) { s.edges.push_back({line[i], line[i + 1]}); }
        shapes.push_back(s); }
    { Shape s{"star, node 1 is a leaf", {}}; for (int i = 3; i <= n; ++i) s.edges.push_back({2, i}); s.edges.push_back({1, 2}); shapes.push_back(s); }
    { Shape s{"random: parent of i is random earlier node", {}}; for (int i = 2; i <= n; ++i) s.edges.push_back({1 + (int)(rng() % (i - 1)), i}); shapes.push_back(s); }
    { Shape s{"complete binary tree, node 1 at the top", {}}; for (int i = 2; i <= n; ++i) s.edges.push_back({i / 2, i}); shapes.push_back(s); }
    printf("| shape (100000 nodes) | height with root 1 | smallest height over all roots | largest height over all roots |\n|:---|---:|---:|---:|\n");
    for (auto& s : shapes) {
        vector<vector<int>> adj(n + 1);
        for (auto [a, b] : s.edges) { adj[a].push_back(b); adj[b].push_back(a); }
        auto d1 = bfs(adj, 1);
        int a = int(max_element(d1.begin() + 1, d1.end()) - d1.begin());
        auto da = bfs(adj, a);
        int b = int(max_element(da.begin() + 1, da.end()) - da.begin());
        auto db = bfs(adj, b);
        int lo = n, hi = 0;
        for (int v = 1; v <= n; ++v) { int e = max(da[v], db[v]); lo = min(lo, e); hi = max(hi, e); }   // farthest node from any v is a or b
        printf("| %s | %d | %d | %d |\n", s.name.c_str(), *max_element(d1.begin() + 1, d1.end()), lo, hi);
    }
}
