#include <bits/stdc++.h>
using namespace std;
int n;
vector<vector<pair<int, int>>> g;
vector<int> par, dep, pw;
void dfs(int v, int p) {
    for (auto [to, w] : g[v])
        if (to != p) par[to] = v, dep[to] = dep[v] + 1, pw[to] = w, dfs(to, v);
}
void readTree(bool weighted) {
    cin >> n;
    g.assign(n + 1, {}); par = dep = pw = vector<int>(n + 1);
    for (int i = 1; i < n; ++i) {
        int a, b, w = 1; cin >> a >> b; if (weighted) cin >> w;
        g[a].push_back({b, w}); g[b].push_back({a, w});
    }
    dfs(1, 0);
}
int main() {
    readTree(false);
    int q; cin >> q;
    while (q--) {
        int v, j; cin >> v >> j;
        for (long long s = 0; s < (1LL << j) && v; ++s) v = par[v];
        cout << (v ? v : -1) << "\n";
    }
}
