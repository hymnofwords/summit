#include <bits/stdc++.h>
using namespace std;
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
// orient every edge along the depth-first walk: tree edges down, back edges up
vector<pair<int, int>> orient(const Graph& g) {
    vector<int> tin(g.n + 1, 0);
    vector<char> used(g.m, 0);
    vector<pair<int, int>> out(g.m);
    int timer = 0;
    function<void(int)> dfs = [&](int v) {
        tin[v] = ++timer;
        for (auto [to, id] : g.adj[v]) {
            if (used[id]) continue;
            used[id] = 1;
            out[id] = {v, to};
            if (!tin[to]) dfs(to);
        }
    };
    for (int v = 1; v <= g.n; ++v)
        if (!tin[v]) dfs(v);
    return out;
}
bool strong(int n, const vector<pair<int, int>>& arcs) {
    for (int dir = 0; dir < 2; ++dir) {
        vector<vector<int>> to(n + 1);
        for (auto [a, b] : arcs)
            if (dir) to[b].push_back(a);
            else to[a].push_back(b);
        vector<char> seen(n + 1, 0);
        vector<int> st = {1};
        seen[1] = 1;
        int reached = 1;
        while (!st.empty()) {
            int v = st.back();
            st.pop_back();
            for (int u : to[v])
                if (!seen[u]) seen[u] = 1, ++reached, st.push_back(u);
        }
        if (reached != n) return false;
    }
    return true;
}
int main() {
    int n, m;
    cin >> n >> m;
    Graph g(n);
    for (int i = 0; i < m; ++i) { int a, b; cin >> a >> b; g.add(a, b); }
    bool any = false;
    for (int mask = 0; mask < (1 << m) && !any; ++mask) {
        auto arcs = g.edges;
        for (int i = 0; i < m; ++i)
            if (mask >> i & 1) swap(arcs[i].first, arcs[i].second);
        any = strong(n, arcs);
    }
    cout << (any ? "YES" : "NO") << "\n";
}
