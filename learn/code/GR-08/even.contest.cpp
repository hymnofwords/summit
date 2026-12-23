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
// [endregion]
int main() {
    int n, m;
    cin >> n >> m;
    Graph g(n);
    for (int i = 0; i < m; ++i) { int a, b; cin >> a >> b; g.add(a, b); }
    vector<int> want(n + 1, 0);
    for (int v = 1; v <= n; ++v) cin >> want[v];
    vector<int> p(n + 1), odd(want);
    iota(p.begin(), p.end(), 0);
    function<int(int)> find = [&](int x) { return p[x] == x ? x : p[x] = find(p[x]); };
    int comps = n;
    for (auto [a, b] : g.edges) {
        int x = find(a), y = find(b);
        if (x != y) p[x] = y, odd[y] ^= odd[x], --comps;   // parity of marks travels to the new root
    }
    bool ok = true;
    for (int v = 1; v <= n; ++v)
        if (find(v) == v && odd[v]) ok = false;
    long long ways = 1;
    for (int i = 0; i < m - n + comps; ++i) ways = ways * 2 % 1000000007;
    cout << ways << " " << (ok ? "YES" : "NO") << "\n";
}
