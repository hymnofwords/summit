#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const int MOD = 1000000007;
int main() {
    int n;
    cin >> n;
    vector<int> f(1 << n), g(1 << n);
    for (int& x : f) cin >> x;
    for (int& x : g) cin >> x;
    vector<ll> h(1 << n, 0);
    for (int a = 0; a < (1 << n); ++a)
        for (int b = 0; b < (1 << n); ++b) h[a | b] = (h[a | b] + (ll)f[a] * g[b]) % MOD;
    for (ll x : h) cout << x << " ";
    cout << "\n";
}
