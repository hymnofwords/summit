#include <bits/stdc++.h>
using namespace std;
// How deep does a recursive search go, and how large does an explicit stack get? n = 100000 nodes, five shapes.
// Both numbers are measured with an explicit stack so that this program itself cannot overflow.
int main() {
    int n = 100000; mt19937_64 rng(7);
    struct Shape { const char* name; vector<pair<int, int>> edges; };
    vector<Shape> shapes;
    { Shape s{"path 1-2-...-n", {}}; for (int i = 2; i <= n; ++i) s.edges.push_back({i - 1, i}); shapes.push_back(s); }
    { Shape s{"star around node 1", {}}; for (int i = 2; i <= n; ++i) s.edges.push_back({1, i}); shapes.push_back(s); }
    { Shape s{"random tree (each node joins an earlier one)", {}}; for (int i = 2; i <= n; ++i) s.edges.push_back({1 + (int)(rng() % (i - 1)), i}); shapes.push_back(s); }
    { Shape s{"binary tree (node i joins i / 2)", {}}; for (int i = 2; i <= n; ++i) s.edges.push_back({i / 2, i}); shapes.push_back(s); }
    { Shape s{"grid 316 by 316 (roads between neighbouring cells)", {}}; int w = 316; n = w * w;
      for (int r = 0; r < w; ++r) {
        for (int c = 0; c < w; ++c) {
          if (c + 1 < w) s.edges.push_back({r * w + c + 1, r * w + c + 2});
          if (r + 1 < w) s.edges.push_back({r * w + c + 1, (r + 1) * w + c + 1});
        }
      }
      shapes.push_back(s); }
    printf("| shape | nodes | recursion depth of a true depth-first search | largest explicit stack (mark when pushed) |\n|:---|---:|---:|---:|\n");
    for (auto& s : shapes) {
        int nodes = 0; for (auto [a, b] : s.edges) nodes = max(nodes, max(a, b));
        vector<vector<int>> adj(nodes + 1);
        for (auto [a, b] : s.edges) { adj[a].push_back(b); adj[b].push_back(a); }
        // true depth-first order with a path stack: its size is the recursion depth
        vector<char> seen(nodes + 1, 0); vector<int> next(nodes + 1, 0), path = {1}; seen[1] = 1; size_t deepest = 1;
        while (!path.empty()) { int v = path.back(); if (next[v] < (int)adj[v].size()) { int w = adj[v][next[v]++]; if (!seen[w]) { seen[w] = 1; path.push_back(w); deepest = max(deepest, path.size()); } } else path.pop_back(); }
        // stack that marks on push
        vector<char> seen2(nodes + 1, 0); vector<int> st = {1}; seen2[1] = 1; size_t widest = 1;
        while (!st.empty()) { int v = st.back(); st.pop_back(); for (int w : adj[v]) if (!seen2[w]) { seen2[w] = 1; st.push_back(w); } widest = max(widest, st.size()); }
        printf("| %s | %d | %zu | %zu |\n", s.name, nodes, deepest, widest);
    }
}
