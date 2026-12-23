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
// choose projects, each with a profit (maybe negative); choosing u forces v: best total
ll bestClosure(const vector<int>& p, const vector<pair<int, int>>& needs) {
    int n = p.size();
    Dinic d(n + 2);
    ll positive = 0;
    for (int i = 0; i < n; ++i)
        if (p[i] > 0) d.add(n, i, p[i]), positive += p[i];       // cut = give up this gain
        else d.add(i, n + 1, -p[i]);                             // cut = pay this cost
    for (auto [u, v] : needs) d.add(u, v, LLONG_MAX / 4);        // may never be cut
    return positive - d.run(n, n + 1);
}
// [endregion]
int main() {
    int n, m;
    cin >> n >> m;
    vector<int> p(n);
    for (int& x : p) cin >> x;
    vector<pair<int, int>> e(m);
    for (auto& [u, v] : e) cin >> u >> v;
    cout << bestClosure(p, e) << "\n";
}
