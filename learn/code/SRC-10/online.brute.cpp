#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    int n;
    cin >> n;
    vector<ll> g(n, 0), f(n, 0);
    for (int i = 1; i < n; ++i) cin >> g[i];
    f[0] = 1;
    for (int i = 1; i < n; ++i)
        for (int j = 1; j <= i; ++j) f[i] = (f[i] + g[j] * f[i - j]) % 998244353;
    for (ll x : f) cout << x << " ";
    cout << "\n";
}
