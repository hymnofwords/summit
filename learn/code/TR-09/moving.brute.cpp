#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    int n, q;
    cin >> n >> q;
    vector<ll> w(n);
    for (ll& x : w) cin >> x;
    vector<vector<int>> d(n, vector<int>(n, 1000));
    for (int i = 0; i < n; ++i) d[i][i] = 0;
    vector<pair<int, int>> e;
    for (int i = 1; i < n; ++i) {
        int a, b;
        cin >> a >> b;
        d[a][b] = d[b][a] = 1, e.push_back({a, b});
    }
    for (int m = 0; m < n; ++m) for (int i = 0; i < n; ++i) for (int j = 0; j < n; ++j) d[i][j] = min(d[i][j], d[i][m] + d[m][j]);
    vector<char> on(n, 0);
    while (q--) {
        int t, v;
        cin >> t >> v;
        if (t == 1) {
            cin >> w[v];
            ll best = 0;
            for (int s = 0; s < 1 << n; ++s) {
                bool ok = true;
                for (auto [a, b] : e) ok &= !((s >> a & 1) && (s >> b & 1));
                ll sum = 0;
                for (int i = 0; i < n; ++i) if (s >> i & 1) sum += w[i];
                if (ok) best = max(best, sum);
            }
            cout << best << "\n";
        } else {
            on[v] ^= 1;
            int best = -1;
            for (int i = 0; i < n; ++i) for (int j = i; j < n; ++j) if (on[i] && on[j]) best = max(best, d[i][j]);
            cout << best << "\n";
        }
    }
}
