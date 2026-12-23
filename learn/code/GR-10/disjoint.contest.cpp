#include <bits/stdc++.h>
using namespace std;
using ll = long long;
// [region snippet]
struct Dinic {
    struct Edge { int to, rev; ll cap; };
    vector<vector<Edge>> g;
    vector<int> level, it;
    explicit Dinic(int n) : g(n), level(n), it(n) {}
    void add(int u, int v, ll c) {
        g[u].push_back({v, (int)g[v].size(), c});
        g[v].push_back({u, (int)g[u].size() - 1, 0});            // the reverse edge starts empty
    }
    bool layers(int s, int t) {                                   // BFS distances in the residual graph
        fill(level.begin(), level.end(), -1);
        queue<int> q;
        level[s] = 0;
        q.push(s);
        while (!q.empty()) {
            int u = q.front();
            q.pop();
            for (auto& e : g[u])
                if (e.cap > 0 && level[e.to] < 0) level[e.to] = level[u] + 1, q.push(e.to);
        }
        return level[t] >= 0;
    }
    ll push(int u, int t, ll limit) {                             // one path that goes one layer down each step
        if (u == t) return limit;
        for (int& i = it[u]; i < (int)g[u].size(); ++i) {
            Edge& e = g[u][i];
            if (e.cap <= 0 || level[e.to] != level[u] + 1) continue;
            ll got = push(e.to, t, min(limit, e.cap));
            if (got > 0) {
                e.cap -= got;
                g[e.to][e.rev].cap += got;
                return got;
            }
        }
        return 0;
    }
    ll flow(int s, int t) {
        ll total = 0;
        while (layers(s, t)) {
            fill(it.begin(), it.end(), 0);
            while (ll got = push(s, t, LLONG_MAX)) total += got;
        }
        return total;
    }
};
// most paths from s to t that share no vertex except s and t: split every vertex into an "in" and an "out"
ll vertexDisjoint(int n, const vector<pair<int, int>>& edges, int s, int t) {
    Dinic d(2 * n);
    for (int v = 0; v < n; ++v) d.add(2 * v, 2 * v + 1, (v == s || v == t) ? n + (ll)edges.size() : 1);
    for (auto [u, v] : edges) d.add(2 * u + 1, 2 * v, 1);        // an edge may be used once
    return d.flow(2 * s, 2 * t + 1);
}
// [endregion]
int main() {
    int n, m;
    cin >> n >> m;
    vector<pair<int, int>> edges(m);
    for (auto& [u, v] : edges) cin >> u >> v, --u, --v;
    cout << vertexDisjoint(n, edges, 0, n - 1) << "\n";
}
