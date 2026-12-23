#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    int n, m;
    ll p;
    cin >> n >> m >> p;
    vector<vector<ll>> a(n, vector<ll>(m + 1));
    for (auto& row : a)
        for (ll& v : row) cin >> v;
    ll total = 1, count = 0;
    for (int i = 0; i < m; ++i) total *= p;
    vector<ll> first;
    for (ll code = 0; code < total; ++code) {
        vector<ll> x(m);
        ll c = code;
        for (ll& v : x) v = c % p, c /= p;
        bool ok = true;
        for (auto& row : a) {
            ll s = 0;
            for (int j = 0; j < m; ++j) s += row[j] * x[j];
            ok &= s % p == row[m];
        }
        if (ok && ++count == 1) first = x;
    }
    cout << count;
    if (count == 1)
        for (ll v : first) cout << " " << v;
    cout << "\n";
}
