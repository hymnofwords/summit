#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    int n, m, k;
    cin >> n >> m >> k;
    vector<array<ll, 3>> e(m);
    for (auto& [u, v, w] : e) cin >> u >> v >> w;
    vector<vector<ll>> d(k + 1, vector<ll>(n, LLONG_MAX / 4));
    d[0][0] = 0;
    for (int round = 0; round < n * (k + 1) + 1; ++round)
        for (auto [u, v, w] : e)
            for (int j = 0; j <= k; ++j) {
                d[j][v] = min(d[j][v], d[j][u] + w);
                if (j < k) d[j + 1][v] = min(d[j + 1][v], d[j][u]);
            }
    ll best = LLONG_MAX / 4;
    for (int j = 0; j <= k; ++j) best = min(best, d[j][n - 1]);
    cout << (best >= LLONG_MAX / 4 ? -1 : best) << "\n";
}
