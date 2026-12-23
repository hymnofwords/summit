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
    vector<int> want(n + 1, 0);
    for (int v = 1; v <= n; ++v) cin >> want[v];
    long long even = 0;
    bool ok = false;
    for (int mask = 0; mask < (1 << m); ++mask) {
        vector<int> d(n + 1, 0);
        for (int i = 0; i < m; ++i)
            if (mask >> i & 1) d[g.edges[i].first] ^= 1, d[g.edges[i].second] ^= 1;
        if (d == vector<int>(n + 1, 0)) ++even;
        if (d == want) ok = true;
    }
    cout << even % 1000000007 << " " << (ok ? "YES" : "NO") << "\n";
}
