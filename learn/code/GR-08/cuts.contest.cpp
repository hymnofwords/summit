#include <bits/stdc++.h>
using namespace std;
// [region snippet]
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
struct Iterative {
    vector<int> tin, low, order, par;               // par[v] = id of the edge used to reach v
    Iterative(const Graph& g) : tin(g.n + 1), low(g.n + 1), par(g.n + 1, -1) {
        vector<size_t> at(g.n + 1, 0);
        int timer = 0;
        for (int s = 1; s <= g.n; ++s) {
            if (tin[s]) continue;
            vector<int> st = {s};
            tin[s] = low[s] = ++timer;
            order.push_back(s);
            while (!st.empty()) {
                int v = st.back();
                if (at[v] < g.adj[v].size()) {
                    auto [to, id] = g.adj[v][at[v]++];
                    if (id == par[v]) continue;
                    if (tin[to]) low[v] = min(low[v], tin[to]);
                    else {
                        tin[to] = low[to] = ++timer;
                        par[to] = id;
                        order.push_back(to);
                        st.push_back(to);
                    }
                } else {
                    st.pop_back();
                    if (!st.empty()) low[st.back()] = min(low[st.back()], low[v]);
                }
            }
        }
    }
};
// [endregion]
int main() {
    int n, m;
    cin >> n >> m;
    Graph g(n);
    for (int i = 0; i < m; ++i) { int a, b; cin >> a >> b; g.add(a, b); }
    Iterative t(g);
    vector<char> cut(n + 1, 0);
    vector<int> children(n + 1, 0);
    for (int v : t.order) {
        if (t.par[v] == -1) continue;
        auto [a, b] = g.edges[t.par[v]];
        int p = a == v ? b : a;
        ++children[p];
        if (t.par[p] != -1 && t.low[v] >= t.tin[p]) cut[p] = 1;
    }
    for (int v = 1; v <= n; ++v)
        if (t.par[v] == -1) cut[v] = children[v] >= 2;          // the root rule
    vector<int> out;
    for (int v = 1; v <= n; ++v) if (cut[v]) out.push_back(v);
    cout << out.size() << "\n";
    for (int x : out) cout << x << " ";
    cout << "\n";
}
