#include <bits/stdc++.h>
using namespace std;
using ll = long long;
// [region snippet]
// hill climbing for maximum cut: flip the lowest-numbered vertex that gains, until none does
ll climb(const vector<vector<pair<int, int>>>& g, vector<int>& side) {
    int n = g.size();
    vector<ll> gain(n, 0);
    ll cut = 0;
    for (int v = 0; v < n; ++v)
        for (auto [u, w] : g[v]) {
            gain[v] += side[u] == side[v] ? w : -w;
            if (v < u && side[u] != side[v]) cut += w;
        }
    for (int v = 0; v < n;) {
        if (gain[v] <= 0) { ++v; continue; }
        cut += gain[v];
        side[v] ^= 1;
        gain[v] = -gain[v];
        for (auto [u, w] : g[v]) gain[u] += side[u] == side[v] ? 2 * w : -2 * w;   // neighbours only
        v = 0;
    }
    return cut;
}
// [endregion]
int main() {
    int n, m;
    cin >> n >> m;
    vector<vector<pair<int, int>>> g(n);
    vector<array<int, 3>> edges(m);
    for (auto& [a, b, w] : edges) {
        cin >> a >> b >> w;
        g[a].push_back({b, w}), g[b].push_back({a, w});
    }
    vector<int> side(n);
    for (int& s : side) cin >> s;
    ll cut = climb(g, side);
    cout << cut << "\n";
    for (int s : side) cout << s << " ";
    cout << "\n";
}
