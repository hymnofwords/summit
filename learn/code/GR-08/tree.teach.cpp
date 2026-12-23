#include <bits/stdc++.h>
using namespace std;
// [region solve]
struct Graph {
    int n, m = 0;
    vector<vector<pair<int, int>>> adj;            // (neighbour, edge id)
    vector<pair<int, int>> edges;
    Graph(int size) : n(size), adj(size + 1) {}
    void add(int a, int b) {
        adj[a].push_back({b, m});
        adj[b].push_back({a, m});
        edges.push_back({a, b});
        ++m;
    }
};
struct LowLink {
    const Graph& g;
    vector<int> tin, low;
    vector<char> bridge, cut;
    int timer = 0;
    LowLink(const Graph& graph) : g(graph), tin(g.n + 1), low(g.n + 1), bridge(g.m), cut(g.n + 1) {
        for (int v = 1; v <= g.n; ++v)
            if (!tin[v]) dfs(v, -1);
    }
    void dfs(int v, int parentEdge) {
        tin[v] = low[v] = ++timer;
        int children = 0;
        for (auto [to, id] : g.adj[v]) {
            if (id == parentEdge) continue;         // skip the edge we came by, not the vertex
            if (tin[to]) {
                low[v] = min(low[v], tin[to]);      // back edge
            } else {
                dfs(to, id);
                ++children;
                low[v] = min(low[v], low[to]);
                if (low[to] > tin[v]) bridge[id] = 1;
                if (parentEdge != -1 && low[to] >= tin[v]) cut[v] = 1;
            }
        }
        if (parentEdge == -1 && children >= 2) cut[v] = 1;
    }
};
// [endregion]
int main() {
    int n, m;
    cin >> n >> m;
    Graph g(n);
    for (int i = 0; i < m; ++i) { int a, b; cin >> a >> b; g.add(a, b); }
    LowLink t(g);
    int comps = 0, back = g.m;
    vector<char> seen(g.n + 1, 0);
    for (int v = 1; v <= g.n; ++v) {
        if (seen[v]) continue;
        ++comps;
        vector<int> st = {v};
        seen[v] = 1;
        while (!st.empty()) {
            int x = st.back();
            st.pop_back();
            for (auto [to, id] : g.adj[x])
                if (!seen[to]) seen[to] = 1, st.push_back(to);
        }
    }
    back -= g.n - comps;                            // every other edge is a tree edge
    cout << comps << " " << g.n - comps << " " << back << "\n";
}
