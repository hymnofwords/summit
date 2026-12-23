#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    int n, k;
    cin >> n >> k;
    vector<ll> a(n);
    for (ll& x : a) cin >> x;
    vector<vector<ll>> d(k + 1, vector<ll>(n + 1, LLONG_MAX / 4));
    d[0][0] = 0;
    for (int c = 1; c <= k; ++c)
        for (int i = 1; i <= n; ++i) {
            ll s = 0;
            for (int j = i - 1; j >= 0; --j) {
                s += a[j];
                d[c][i] = min(d[c][i], d[c - 1][j] + s * s);
            }
        }
    cout << d[k][n] << "\n";
}
