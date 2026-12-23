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
    // a tree edge joins the block of the parent's tree edge unless the child cannot climb above the parent
    vector<int> b(m, -1), of(n + 1, -1);
    int k = 0;
    auto other = [&](int e, int v) { return g.edges[e].first == v ? g.edges[e].second : g.edges[e].first; };
    for (int v : t.order) {
        if (t.par[v] == -1) continue;
        int p = other(t.par[v], v);
        of[v] = (t.par[p] != -1 && t.low[v] < t.tin[p]) ? of[p] : k++;
        b[t.par[v]] = of[v];
    }
    for (int i = 0; i < m; ++i) {
        if (b[i] != -1) continue;                    // a back edge belongs with its deeper end
        auto [x, y] = g.edges[i];
        b[i] = of[t.tin[x] > t.tin[y] ? x : y];
    }
    map<int, int> first;
    for (int i = 0; i < m; ++i) {
        if (!first.count(b[i])) first[b[i]] = i + 1;
        cout << first[b[i]] << " ";
    }
    cout << "\n";
}
