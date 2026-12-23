// Brute force: for every pair, test by climbing whether one town lies below the other.
#include <bits/stdc++.h>
using namespace std;
int n;
vector<int> val, par;
vector<vector<int>> g;
void root(int u, int p) {
    par[u] = p;
    for (int v : g[u])
        if (v != p) root(v, u);
}
int main() {
    cin >> n;
    val.assign(n + 1, 0);
    par.assign(n + 1, 0);
    g.assign(n + 1, {});
    for (int v = 1; v <= n; ++v) cin >> val[v];
    for (int i = 1; i < n; ++i) {
        int a, b;
        cin >> a >> b;
        g[a].push_back(b);
        g[b].push_back(a);
    }
    root(1, 0);
    int peaks = 0;
    for (int v = 1; v <= n; ++v) {
        bool ok = true;
        for (int u = 1; u <= n; ++u) {
            if (u == v) continue;
            bool below = false;
            for (int x = u; x; x = par[x])
                if (x == v) below = true;
            if (below && val[u] >= val[v]) ok = false;
        }
        peaks += ok;
    }
    cout << peaks << "\n";
}
