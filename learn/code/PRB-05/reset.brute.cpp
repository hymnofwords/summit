#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const ll M = 1000000007;
ll pw(ll b, ll e) {
    ll r = 1;
    for (; e; e >>= 1, b = b * b % M)
        if (e & 1) r = r * b % M;
    return r;
}
int main() {
    int n;
    cin >> n;
    vector<int> p(n);
    for (int& x : p) cin >> x;
    // E_i - q_i E_{i+1} - (1 - q_i) E_0 = 1, E_n = 0; Gaussian elimination
    vector<vector<ll>> a(n, vector<ll>(n + 1, 0));
    for (int i = 0; i < n; ++i) {
        ll q = p[i] * pw(100, M - 2) % M;
        a[i][i] = (a[i][i] + 1) % M;
        if (i + 1 < n) a[i][i + 1] = (a[i][i + 1] + M - q) % M;
        a[i][0] = (a[i][0] + M - (1 - q + M) % M) % M;
        a[i][n] = 1;
    }
    for (int c = 0; c < n; ++c) {
        int r = c;
        while (!a[r][c]) ++r;
        swap(a[r], a[c]);
        ll inv = pw(a[c][c], M - 2);
        for (ll& x : a[c]) x = x * inv % M;
        for (int k = 0; k < n; ++k) {
            if (k == c || !a[k][c]) continue;
            ll f = a[k][c];
            for (int j = 0; j <= n; ++j) a[k][j] = (a[k][j] + (M - f) * a[c][j]) % M;
        }
    }
    cout << a[0][n] << "\n";
}
