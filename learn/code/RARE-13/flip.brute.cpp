#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    int n, m, q;
    cin >> n >> m >> q;
    vector<vector<pair<int, int>>> g(n);
    vector<array<int, 3>> edges(m);
    for (auto& [a, b, w] : edges) {
        cin >> a >> b >> w;
        g[a].push_back({b, w}), g[b].push_back({a, w});
    }
    vector<int> side(n, 0);
    while (q--) {
        int v;
        cin >> v;
        side[v] ^= 1;
        ll cut = 0;
        for (auto [a, b, w] : edges)
            if (side[a] != side[b]) cut += w;
        cout << cut << "\n";
    }
}
