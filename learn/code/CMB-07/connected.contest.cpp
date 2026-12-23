#include <bits/stdc++.h>
using namespace std;
using ll = long long;
// [region snippet]
const ll MOD = 1000000007;
ll power(ll b, ll e) {
    ll r = 1;
    for (b %= MOD; e > 0; e >>= 1, b = b * b % MOD)
        if (e & 1) r = r * b % MOD;
    return r;
}
ll inverse(ll a) { return power(a, MOD - 2); }
// labelled connected graphs on n vertices: all graphs minus those where vertex 1's part is smaller
vector<ll> connectedGraphs(int n) {
    vector<vector<ll>> C(n + 1, vector<ll>(n + 1, 0));
    for (int i = 0; i <= n; ++i) {
        C[i][0] = 1;
        for (int j = 1; j <= i; ++j) C[i][j] = (C[i - 1][j - 1] + C[i - 1][j]) % MOD;
    }
    vector<ll> all(n + 1), con(n + 1, 0);
    for (int i = 0; i <= n; ++i) all[i] = power(2, (ll)i * (i - 1) / 2);
    for (int i = 1; i <= n; ++i) {
        con[i] = all[i];
        for (int k = 1; k < i; ++k)          // k = size of the part containing vertex 1
            con[i] = (con[i] - con[k] * C[i - 1][k - 1] % MOD * all[i - k] % MOD + MOD) % MOD;
    }
    return con;
}
// [endregion]
int main() {
    int n;
    cin >> n;
    cout << connectedGraphs(n)[n] << "\n";
}
