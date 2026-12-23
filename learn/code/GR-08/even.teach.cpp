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
// pick edges so that exactly the vertices with want = 1 get odd degree
bool parityJoin(const Graph& g, vector<int> want, vector<char>& take) {
    take.assign(g.m, 0);
    vector<char> seen(g.n + 1, 0);
    bool ok = true;
    function<void(int, int)> dfs = [&](int v, int parentEdge) {
        seen[v] = 1;
        for (auto [to, id] : g.adj[v])
            if (!seen[to]) {
                dfs(to, id);
                if (want[to]) {                      // the child still needs one more edge
                    take[id] = 1;
                    want[v] ^= 1;
                }
            }
        if (parentEdge == -1 && want[v]) ok = false;
    };
    for (int v = 1; v <= g.n; ++v)
        if (!seen[v]) dfs(v, -1);
    return ok;
}
// [endregion]
int main() {
    int n, m;
    cin >> n >> m;
    Graph g(n);
    for (int i = 0; i < m; ++i) { int a, b; cin >> a >> b; g.add(a, b); }
    vector<int> want(n + 1, 0);
    for (int v = 1; v <= n; ++v) cin >> want[v];
    vector<int> p(n + 1);
    iota(p.begin(), p.end(), 0);
    function<int(int)> find = [&](int x) { return p[x] == x ? x : p[x] = find(p[x]); };
    int comps = n;
    for (auto [a, b] : g.edges)
        if (find(a) != find(b)) p[find(a)] = find(b), --comps;
    long long ways = 1;
    for (int i = 0; i < m - n + comps; ++i) ways = ways * 2 % 1000000007;
    vector<char> take;
    bool ok = parityJoin(g, want, take);
    cout << ways << " " << (ok ? "YES" : "NO") << "\n";
}
