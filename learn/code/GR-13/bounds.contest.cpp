#include <bits/stdc++.h>
using namespace std;
using ll = long long;
// [region snippet]
struct Dinic {
    struct Arc { int to; ll cap; };
    vector<Arc> a;
    vector<vector<int>> g;
    vector<int> level, it;
    explicit Dinic(int n) : g(n) {}
    int add(int u, int v, ll cap) {
        g[u].push_back(a.size()), a.push_back({v, cap});
        g[v].push_back(a.size()), a.push_back({u, 0});
        return a.size() - 2;
    }
    bool bfs(int s, int t) {
        level.assign(g.size(), -1), level[s] = 0;
        queue<int> q;
        q.push(s);
        while (!q.empty()) {
            int u = q.front();
            q.pop();
            for (int i : g[u])
                if (a[i].cap > 0 && level[a[i].to] < 0) level[a[i].to] = level[u] + 1, q.push(a[i].to);
        }
        return level[t] >= 0;
    }
    ll dfs(int u, int t, ll f) {
        if (u == t) return f;
        for (int& k = it[u]; k < (int)g[u].size(); ++k) {
            int i = g[u][k], v = a[i].to;
            if (a[i].cap > 0 && level[v] == level[u] + 1) {
                ll got = dfs(v, t, min(f, a[i].cap));
                if (got) { a[i].cap -= got, a[i ^ 1].cap += got; return got; }
            }
        }
        return 0;
    }
    ll run(int s, int t) {
        ll total = 0;
        while (bfs(s, t)) {
            it.assign(g.size(), 0);
            while (ll f = dfs(s, t, LLONG_MAX)) total += f;
        }
        return total;
    }
};
struct Edge { int u, v, lo, hi; };
// a circulation with lo <= flow <= hi on every edge: returns the flows, or empty if impossible
vector<int> circulation(int n, const vector<Edge>& es) {
    Dinic d(n + 2);
    vector<ll> excess(n, 0);
    vector<int> id;
    for (auto& e : es) {
        id.push_back(d.add(e.u, e.v, e.hi - e.lo));          // only the optional part
        excess[e.v] += e.lo, excess[e.u] -= e.lo;           // the forced part moves supply
    }
    ll need = 0;
    for (int v = 0; v < n; ++v)
        if (excess[v] > 0) d.add(n, v, excess[v]), need += excess[v];
        else if (excess[v] < 0) d.add(v, n + 1, -excess[v]);
    if (d.run(n, n + 1) != need) return {};
    vector<int> f;
    for (int i = 0; i < (int)es.size(); ++i) f.push_back(es[i].lo + d.a[id[i] ^ 1].cap);
    return f;
}
// [endregion]
int main() {
    int n, m;
    cin >> n >> m;
    vector<Edge> es(m);
    for (auto& e : es) cin >> e.u >> e.v >> e.lo >> e.hi;
    auto f = circulation(n, es);
    if (f.empty()) { cout << "NO\n"; return 0; }
    vector<int> bal(n, 0);
    bool ok = true;
    for (int i = 0; i < m; ++i) {
        ok &= f[i] >= es[i].lo && f[i] <= es[i].hi;
        bal[es[i].u] -= f[i], bal[es[i].v] += f[i];
    }
    for (int b : bal) ok &= b == 0;
    cout << (ok ? "YES" : "BAD") << "\n";
}
