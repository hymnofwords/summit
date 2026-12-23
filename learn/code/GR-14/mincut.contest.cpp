#include <bits/stdc++.h>
using namespace std;
using ll = long long;
// [region snippet]
// choose tasks: task i earns val[i] (may be negative); choosing a forces choosing b. Best total by minimum cut
struct Dinic {
    struct E { int to; ll cap; int rev; };
    vector<vector<E>> g;
    vector<int> level, it;
    Dinic(int n) : g(n), level(n), it(n) {}
    void add(int a, int b, ll c) {
        g[a].push_back({b, c, (int)g[b].size()});
        g[b].push_back({a, 0, (int)g[a].size() - 1});
    }
    bool bfs(int s, int t) {
        fill(level.begin(), level.end(), -1);
        queue<int> q;
        level[s] = 0, q.push(s);
        while (!q.empty()) {
            int v = q.front();
            q.pop();
            for (auto& e : g[v])
                if (e.cap > 0 && level[e.to] < 0) level[e.to] = level[v] + 1, q.push(e.to);
        }
        return level[t] >= 0;
    }
    ll dfs(int v, int t, ll f) {
        if (v == t) return f;
        for (int& i = it[v]; i < (int)g[v].size(); ++i) {
            E& e = g[v][i];
            if (e.cap > 0 && level[e.to] == level[v] + 1) {
                ll d = dfs(e.to, t, min(f, e.cap));
                if (d > 0) {
                    e.cap -= d;
                    g[e.to][e.rev].cap += d;
                    return d;
                }
            }
        }
        return 0;
    }
    ll flow(int s, int t) {
        ll total = 0;
        while (bfs(s, t)) {
            fill(it.begin(), it.end(), 0);
            while (ll f = dfs(s, t, LLONG_MAX)) total += f;
        }
        return total;
    }
};
ll bestProfit(const vector<ll>& val, const vector<pair<int, int>>& needs) {
    int n = val.size(), s = n, t = n + 1;
    Dinic d(n + 2);
    ll positive = 0;
    for (int i = 0; i < n; ++i) {
        if (val[i] > 0) d.add(s, i, val[i]), positive += val[i];
        else d.add(i, t, -val[i]);
    }
    for (auto [a, b] : needs) d.add(a, b, LLONG_MAX / 4);
    return positive - d.flow(s, t);
}
// [endregion]
int main() {
    int n, m;
    cin >> n >> m;
    vector<ll> val(n);
    for (ll& x : val) cin >> x;
    vector<pair<int, int>> needs(m);
    for (auto& [a, b] : needs) cin >> a >> b;
    cout << bestProfit(val, needs) << "\n";
}
