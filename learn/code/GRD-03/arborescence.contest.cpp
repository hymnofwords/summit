#include <bits/stdc++.h>
using namespace std;
using ll = long long;
// [region snippet]
// cheapest set of directed edges giving every vertex a path from the root; -1 if impossible
struct Edge { int from, to; ll cost; };
ll arborescence(int n, int root, vector<Edge> edges) {
    ll total = 0;
    while (true) {
        vector<ll> in(n, LLONG_MAX);
        vector<int> parent(n, -1);
        for (auto& e : edges)
            if (e.from != e.to && e.cost < in[e.to]) in[e.to] = e.cost, parent[e.to] = e.from;
        in[root] = 0;
        for (int v = 0; v < n; ++v)
            if (in[v] == LLONG_MAX) return -1;
        vector<int> id(n, -1), seen(n, -1);
        int cycles = 0;
        for (int v = 0; v < n; ++v) {                    // follow cheapest incoming edges
            total += in[v];
            int u = v;
            while (u != root && seen[u] != v && id[u] < 0) seen[u] = v, u = parent[u];
            if (u != root && id[u] < 0) {                // u lies on a new cycle
                for (int w = parent[u]; w != u; w = parent[w]) id[w] = cycles;
                id[u] = cycles++;
            }
        }
        if (cycles == 0) return total;
        int next = cycles;
        for (int v = 0; v < n; ++v)
            if (id[v] < 0) id[v] = next++;
        vector<Edge> shrunk;
        for (auto& e : edges)
            if (id[e.from] != id[e.to]) shrunk.push_back({id[e.from], id[e.to], e.cost - in[e.to]});
        edges = shrunk, n = next, root = id[root];
    }
}
// [endregion]
int main() {
    int n, m;
    cin >> n >> m;
    vector<Edge> e(m);
    for (auto& x : e) cin >> x.from >> x.to >> x.cost;
    cout << arborescence(n, 0, e) << "\n";
}
