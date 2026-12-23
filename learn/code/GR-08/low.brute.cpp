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
int main() {
    int n, m;
    cin >> n >> m;
    Graph g(n);
    for (int i = 0; i < m; ++i) { int a, b; cin >> a >> b; g.add(a, b); }
    vector<int> tin(n + 1), par(n + 1, -1), end(n + 1), at(n + 1);
    int timer = 0;
    function<void(int)> dfs = [&](int v) {
        tin[v] = ++timer;
        for (auto [to, id] : g.adj[v])
            if (!tin[to]) par[to] = id, dfs(to);
        end[v] = timer;
    };
    for (int v = 1; v <= n; ++v) if (!tin[v]) dfs(v);
    set<int> treeEdges(par.begin() + 1, par.end());
    for (int v = 1; v <= n; ++v) {
        int low = tin[v];                            // by definition: subtree vertices plus one back edge
        for (int u = 1; u <= n; ++u) {
            if (tin[u] < tin[v] || tin[u] > end[v]) continue;
            low = min(low, tin[u]);
            for (auto [to, id] : g.adj[u])
                if (!treeEdges.count(id)) low = min(low, tin[to]);
        }
        cout << tin[v] << " " << low << "\n";
    }
}
