#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    int n;
    ll p;
    cin >> n >> p;
    vector<vector<ll>> a(n, vector<ll>(n));
    for (auto& row : a)
        for (ll& v : row) cin >> v;
    ll total = 1;
    for (int i = 0; i < n * n; ++i) total *= p;
    for (ll code = 0; code < total; ++code) {
        vector<ll> b(n * n);
        ll c = code;
        for (ll& v : b) v = c % p, c /= p;
        bool ok = true;
        for (int i = 0; i < n && ok; ++i)
            for (int j = 0; j < n && ok; ++j) {
                ll s = 0;
                for (int k = 0; k < n; ++k) s += a[i][k] * b[k * n + j];
                ok = s % p == (i == j);
            }
        if (ok) {
            for (ll v : b) cout << v << " ";
            cout << "\n";
            return 0;
        }
    }
    cout << "NO\n";
}
