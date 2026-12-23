#include <bits/stdc++.h>
using namespace std;
using ll = long long;
// [region snippet]
// the same interface shape as AtCoder Library mincostflow: cheapest cost for every flow amount
struct MinCost {
    struct Arc { int to, cap, cost; };
    int n;
    vector<Arc> a;
    vector<vector<int>> g;
    explicit MinCost(int size) : n(size), g(size) {}
    void addEdge(int u, int v, int cap, int cost) {          // costs must be non-negative
        g[u].push_back(a.size()), a.push_back({v, cap, cost});
        g[v].push_back(a.size()), a.push_back({u, 0, -cost});
    }
    vector<pair<int, ll>> slope(int s, int t) {
        vector<pair<int, ll>> points{{0, 0}};
        vector<ll> h(n, 0), d(n);
        vector<int> from(n);
        for (;;) {
            d.assign(n, LLONG_MAX), d[s] = 0;
            priority_queue<pair<ll, int>, vector<pair<ll, int>>, greater<>> q;
            q.push({0, s});
            while (!q.empty()) {
                auto [du, u] = q.top();
                q.pop();
                if (du > d[u]) continue;
                for (int i : g[u]) {
                    if (a[i].cap == 0) continue;
                    ll nd = du + a[i].cost + h[u] - h[a[i].to];      // reduced cost is never negative
                    if (nd < d[a[i].to]) d[a[i].to] = nd, from[a[i].to] = i, q.push({nd, a[i].to});
                }
            }
            if (d[t] == LLONG_MAX) return points;
            for (int v = 0; v < n; ++v)
                if (d[v] < LLONG_MAX) h[v] += d[v];                  // potentials for the next round
            int push = INT_MAX;
            for (int v = t; v != s; v = a[from[v] ^ 1].to) push = min(push, a[from[v]].cap);
            for (int v = t; v != s; v = a[from[v] ^ 1].to) a[from[v]].cap -= push, a[from[v] ^ 1].cap += push;
            auto [f, c] = points.back();
            points.push_back({f + push, c + push * (h[t] - h[s])});
        }
    }
};
// [endregion]
int main() {
    int n, m, s, t;
    cin >> n >> m >> s >> t;
    MinCost net(n);
    while (m--) {
        int u, v, c, w;
        cin >> u >> v >> c >> w;
        net.addEdge(u, v, c, w);
    }
    auto p = net.slope(s, t);
    for (int k = 1, i = 1; i < (int)p.size(); ++k) {       // cost of each whole amount of flow
        if (k > p[i].first) { ++i, --k; continue; }
        ll unit = (p[i].second - p[i - 1].second) / (p[i].first - p[i - 1].first);
        cout << k << " " << p[i - 1].second + unit * (k - p[i - 1].first) << "\n";
    }
    cout << "end\n";
}
