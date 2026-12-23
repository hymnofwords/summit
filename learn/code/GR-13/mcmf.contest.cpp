#include <bits/stdc++.h>
using namespace std;
using ll = long long;
// [region snippet]
struct Arc { int to, cap, cost; };
struct Net {
    vector<Arc> a;                              // arc i and its reverse are i and i ^ 1
    vector<vector<int>> g;
    explicit Net(int n) : g(n) {}
    void add(int u, int v, int cap, int cost) {
        g[u].push_back(a.size()), a.push_back({v, cap, cost});
        g[v].push_back(a.size()), a.push_back({u, 0, -cost});
    }
    pair<int, ll> run(int s, int t) {           // {max flow, its cheapest cost}; no negative cycles
        int n = g.size(), flow = 0;
        ll total = 0;
        for (;;) {
            vector<ll> d(n, LLONG_MAX);
            vector<int> from(n, -1), queued(n, 0);
            deque<int> q{s};
            d[s] = 0;
            while (!q.empty()) {                 // SPFA: shortest path by cost in the residual graph
                int u = q.front();
                q.pop_front(), queued[u] = 0;
                for (int i : g[u])
                    if (a[i].cap > 0 && d[u] + a[i].cost < d[a[i].to]) {
                        d[a[i].to] = d[u] + a[i].cost, from[a[i].to] = i;
                        if (!queued[a[i].to]) queued[a[i].to] = 1, q.push_back(a[i].to);
                    }
            }
            if (d[t] == LLONG_MAX) return {flow, total};
            int push = INT_MAX;
            for (int v = t; v != s; v = a[from[v] ^ 1].to) push = min(push, a[from[v]].cap);
            for (int v = t; v != s; v = a[from[v] ^ 1].to) a[from[v]].cap -= push, a[from[v] ^ 1].cap += push;
            flow += push, total += (ll)push * d[t];
        }
    }
};
// [endregion]
int main() {
    int n, m, s, t;
    cin >> n >> m >> s >> t;
    Net net(n);
    while (m--) {
        int u, v, c, w;
        cin >> u >> v >> c >> w;
        net.add(u, v, c, w);
    }
    auto [f, c] = net.run(s, t);
    cout << f << " " << c << "\n";
}
