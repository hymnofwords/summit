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
// the vertices still reachable from s after a maximum flow: the source side of a minimum cut
vector<int> sourceSide(const Dinic& d, int s) {
    vector<bool> seen(d.g.size(), false);
    vector<int> stack{s};
    seen[s] = true;
    while (!stack.empty()) {
        int u = stack.back();
        stack.pop_back();
        for (auto& e : d.g[u])
            if (e.cap > 0 && !seen[e.to]) seen[e.to] = true, stack.push_back(e.to);
    }
    vector<int> side;
    for (int u = 0; u < (int)seen.size(); ++u)
        if (seen[u]) side.push_back(u);
    return side;
}
// [endregion]
int main() {
    int n, m;
    cin >> n >> m;
    Dinic d(n);
    while (m--) {
        int u, v;
        ll c;
        cin >> u >> v >> c;
        d.add(u - 1, v - 1, c);
    }
    cout << d.flow(0, n - 1) << "\n";
    for (int u : sourceSide(d, 0)) cout << u + 1 << " ";
    cout << "\n";
}
