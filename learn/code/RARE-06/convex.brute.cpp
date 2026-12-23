#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    int n, m;
    cin >> n >> m;
    vector<ll> a(n), b(m);
    for (ll& x : a) cin >> x;
    for (ll& x : b) cin >> x;
    vector<ll> c(n + m - 1, LLONG_MAX);
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < m; ++j) c[i + j] = min(c[i + j], a[i] + b[j]);
    for (ll x : c) cout << x << " ";
    cout << "\n";
}
