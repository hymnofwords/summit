#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    int n, m;
    cin >> n >> m;
    vector<array<ll, 3>> e(m);
    for (auto& x : e) cin >> x[0] >> x[1] >> x[2];
    ll best = -1;
    for (int freeEdge = -1; freeEdge < m; ++freeEdge) {
        vector<ll> d(n, LLONG_MAX / 4);
        d[0] = 0;
        for (int r = 0; r < n + 1; ++r)
            for (int i = 0; i < m; ++i) {
                ll w = i == freeEdge ? 0 : e[i][2];
                if (d[e[i][0]] + w < d[e[i][1]]) d[e[i][1]] = d[e[i][0]] + w;
            }
        if (d[n - 1] < LLONG_MAX / 8 && (best < 0 || d[n - 1] < best)) best = d[n - 1];
    }
    cout << best << "\n";
}
