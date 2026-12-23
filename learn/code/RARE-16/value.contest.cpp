#include <bits/stdc++.h>
using namespace std;
using ll = long long;
// [region snippet]
struct Edge { int from, to; ll cost; };
// total cost of a cheapest arborescence from root, or -1; O(nm), costs non-negative
ll arborescenceCost(int n, int root, vector<Edge> edges) {
    ll total = 0;
    while (true) {
        vector<ll> in(n, LLONG_MAX);
        vector<int> parent(n, -1);
        for (auto& e : edges)
            if (e.from != e.to && e.cost < in[e.to]) in[e.to] = e.cost, parent[e.to] = e.from;
        in[root] = 0;
        for (int v = 0; v < n; ++v)
            if (in[v] == LLONG_MAX) return -1;            // v cannot be entered at all
        vector<int> id(n, -1), seen(n, -1);
        int parts = 0;
        for (int v = 0; v < n; ++v) {
            total += in[v];                               // pay every cheapest entry
            int u = v;
            while (u != root && seen[u] != v && id[u] < 0) seen[u] = v, u = parent[u];
            if (u != root && id[u] < 0) {                 // the walk closed a new cycle at u
                for (int w = parent[u]; w != u; w = parent[w]) id[w] = parts;
                id[u] = parts++;
            }
        }
        if (parts == 0) return total;                     // no cycle: the choices form a tree
        for (int v = 0; v < n; ++v)
            if (id[v] < 0) id[v] = parts++;
        vector<Edge> next;
        for (auto& e : edges)
            if (id[e.from] != id[e.to]) next.push_back({id[e.from], id[e.to], e.cost - in[e.to]});
        edges = next, n = parts, root = id[root];
    }
}
// [endregion]
int main() {
    int n, m, root;
    cin >> n >> m >> root;
    vector<Edge> edges(m);
    for (auto& e : edges) cin >> e.from >> e.to >> e.cost;
    cout << arborescenceCost(n, root, edges) << "\n";
}
