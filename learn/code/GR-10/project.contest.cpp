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
// choose projects; choosing one forces its requirements. Maximise the total profit of the chosen set.
ll bestSelection(const vector<ll>& profit, const vector<pair<int, int>>& needs) {
    int n = profit.size(), s = n, t = n + 1;
    Dinic d(n + 2);
    ll gain = 0;
    for (int i = 0; i < n; ++i) {
        if (profit[i] > 0) d.add(s, i, profit[i]), gain += profit[i];      // lost if i is left out
        else d.add(i, t, -profit[i]);                                      // paid if i is taken
    }
    for (auto [a, b] : needs) d.add(a, b, LLONG_MAX / 4);                  // a without b is forbidden
    return gain - d.flow(s, t);
}
// [endregion]
int main() {
    int n, m;
    cin >> n >> m;
    vector<ll> profit(n);
    for (auto& x : profit) cin >> x;
    vector<pair<int, int>> needs(m);
    for (auto& [a, b] : needs) cin >> a >> b, --a, --b;
    cout << bestSelection(profit, needs) << "\n";
}
