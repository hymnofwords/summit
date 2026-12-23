#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    int k;
    cin >> k;
    int n, m;
    cin >> n >> m;
    vector<int> adj(n, 0);
    while (m--) {
        int a, b;
        cin >> a >> b;
        adj[a - 1] |= 1 << (b - 1);
        adj[b - 1] |= 1 << (a - 1);
    }
    int clique = 0;
    for (int mask = 1; mask < (1 << n); ++mask) {
        bool all = true;
        for (int v = 0; v < n; ++v)
            if (mask >> v & 1) all &= (adj[v] & mask) == (mask & ~(1 << v));
        if (all) clique = max(clique, __builtin_popcount(mask));
    }
    vector<int> colour(n);
    ll ways = 0;
    function<void(int)> go = [&](int v) {
        if (v == n) { ++ways; return; }
        for (int c = 0; c < k; ++c) {
            bool fine = true;
            for (int u = 0; u < v; ++u) fine &= !(adj[v] >> u & 1) || colour[u] != c;
            if (fine) colour[v] = c, go(v + 1);
        }
    };
    go(0);
    cout << clique << " " << ways % 1000000007 << "\n";
}
