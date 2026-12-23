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
// expected steps for a random walk on a connected graph to get from vertex 0 to vertex n-1
ll hittingTime(const vector<vector<int>>& g) {
    int n = g.size(), t = n - 1;
    vector<vector<ll>> m(n, vector<ll>(n + 1, 0));
    for (int v = 0; v < n; ++v) {
        m[v][v] = 1;
        if (v == t) continue;                               // boundary: h[t] = 0
        ll share = inverse(g[v].size());
        for (int to : g[v]) m[v][to] = (m[v][to] - share + MOD) % MOD;
        m[v][n] = 1;                                        // h[v] - average of neighbours = 1
    }
    for (int c = 0; c < n; ++c) {                           // Gauss-Jordan modulo the prime
        int pivot = c;
        while (m[pivot][c] == 0) ++pivot;
        swap(m[c], m[pivot]);
        ll scale = inverse(m[c][c]);
        for (ll& x : m[c]) x = x * scale % MOD;
        for (int r = 0; r < n; ++r) {
            if (r == c || m[r][c] == 0) continue;
            ll f = m[r][c];
            for (int k = c; k <= n; ++k) m[r][k] = (m[r][k] - f * m[c][k] % MOD + MOD) % MOD;
        }
    }
    return m[0][n];
}
// [endregion]
int main() {
    int n, e;
    cin >> n >> e;
    vector<vector<int>> g(n);
    while (e--) {
        int a, b;
        cin >> a >> b;
        g[a].push_back(b), g[b].push_back(a);
    }
    cout << hittingTime(g) << "\n";
}
