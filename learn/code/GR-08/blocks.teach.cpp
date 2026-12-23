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
// block[e] = number of the biconnected component that holds edge e
struct Blocks {
    const Graph& g;
    vector<int> tin, low, block, st;
    int timer = 0, count = 0;
    Blocks(const Graph& graph) : g(graph), tin(g.n + 1), low(g.n + 1), block(g.m, -1) {
        for (int v = 1; v <= g.n; ++v)
            if (!tin[v]) dfs(v, -1);
    }
    void dfs(int v, int parentEdge) {
        tin[v] = low[v] = ++timer;
        for (auto [to, id] : g.adj[v]) {
            if (id == parentEdge) continue;
            if (!tin[to]) {
                st.push_back(id);
                dfs(to, id);
                low[v] = min(low[v], low[to]);
                if (low[to] >= tin[v]) {            // v closes a block
                    int e;
                    do {
                        e = st.back();
                        st.pop_back();
                        block[e] = count;
                    } while (e != id);
                    ++count;
                }
            } else if (tin[to] < tin[v]) {          // back edge, pushed once from below
                st.push_back(id);
                low[v] = min(low[v], tin[to]);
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
    Blocks bl(g);
    vector<int> b = bl.block;
    map<int, int> first;
    for (int i = 0; i < m; ++i) {
        if (!first.count(b[i])) first[b[i]] = i + 1;
        cout << first[b[i]] << " ";
    }
    cout << "\n";
}
