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
int slowLca(int a, int b) {
    while (dep[a] > dep[b]) a = par[a];
    while (dep[b] > dep[a]) b = par[b];
    while (a != b) a = par[a], b = par[b];
    return a;
}
int main() {
    readTree(true);
    int q; cin >> q;
    while (q--) {
        int a, b; cin >> a >> b;
        int c = slowLca(a, b), edges = 0; long long w = 0;
        for (int s : {a, b}) for (int v = s; v != c; v = par[v]) ++edges, w += pw[v];
        cout << edges << " " << w << "\n";
    }
}
