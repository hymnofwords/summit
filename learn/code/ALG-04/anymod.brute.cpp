#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using u64 = unsigned long long;
using cd = complex<double>;
int main() {
    int n, m;
    ll mod;
    cin >> n >> m >> mod;
    vector<ll> a(n), b(m), c(n + m - 1, 0);
    for (ll& x : a) cin >> x;
    for (ll& x : b) cin >> x;
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < m; ++j) c[i + j] = (c[i + j] + a[i] * b[j]) % mod;
    for (ll x : c) cout << x << " ";
    cout << "\n";
}
