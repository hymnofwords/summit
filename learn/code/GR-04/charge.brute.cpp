// Brute force: relax every move from every state until nothing changes.
#include <bits/stdc++.h>
using namespace std;
int main() {
    int n, m, C;
    cin >> n >> m >> C;
    vector<int> p(n + 1);
    for (int i = 1; i <= n; ++i) cin >> p[i];
    vector<array<int, 3>> e;
    for (int i = 0; i < m; ++i) { int u, v, l; cin >> u >> v >> l; e.push_back({u, v, l}); e.push_back({v, u, l}); }
    const long long INF = 1e18;
    vector<vector<long long>> d(n + 1, vector<long long>(C + 1, INF));
    d[1][0] = 0;
    for (bool ch = true; ch;) {
        ch = false;
        for (int v = 1; v <= n; ++v)
            for (int f = 0; f <= C; ++f) {
                if (d[v][f] == INF) continue;
                if (f < C && d[v][f] + p[v] < d[v][f + 1]) { d[v][f + 1] = d[v][f] + p[v]; ch = true; }
                for (auto& x : e)
                    if (x[0] == v && x[2] <= f && d[v][f] < d[x[1]][f - x[2]]) { d[x[1]][f - x[2]] = d[v][f]; ch = true; }
            }
    }
    long long best = INF;
    for (int f = 0; f <= C; ++f) best = min(best, d[n][f]);
    cout << (best == INF ? -1 : best) << "\n";
}
