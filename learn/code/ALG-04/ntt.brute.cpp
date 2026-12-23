#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using u64 = unsigned long long;
using cd = complex<double>;
int main() {
    int n, m;
    cin >> n >> m;
    vector<ll> a(n), b(m);
    for (ll& x : a) cin >> x;
    for (ll& x : b) cin >> x;
    vector<ll> c(n + m - 1, 0);
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < m; ++j) c[i + j] = (c[i + j] + a[i] % 998244353 * (b[j] % 998244353)) % 998244353;
    for (ll x : c) cout << x << " ";
    cout << "\n";
}
