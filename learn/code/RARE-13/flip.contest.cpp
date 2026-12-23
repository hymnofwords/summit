#include <bits/stdc++.h>
using namespace std;
using ll = long long;
// [region snippet]
// gain in cut weight if vertex v changes side: edges to its own side start counting, the others stop
ll flipGain(const vector<vector<pair<int, int>>>& g, const vector<int>& side, int v) {
    ll gain = 0;
    for (auto [u, w] : g[v]) gain += side[u] == side[v] ? w : -w;
    return gain;
}
// [endregion]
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
    ll cut = 0;
    while (q--) {
        int v;
        cin >> v;
        cut += flipGain(g, side, v);          // evaluate before changing the side
        side[v] ^= 1;
        cout << cut << "\n";
    }
}
