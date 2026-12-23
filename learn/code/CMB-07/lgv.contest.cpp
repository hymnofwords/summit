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
// non-intersecting monotone lattice paths from two starts to two ends: a 2 x 2 determinant
ll paths(int dx, int dy) {                       // right and up steps only
    if (dx < 0 || dy < 0) return 0;
    vector<ll> row(dx + 1, 1);
    for (int y = 1; y <= dy; ++y)
        for (int x = 1; x <= dx; ++x) row[x] = (row[x] + row[x - 1]) % MOD;
    return row[dx];
}
ll disjointPairs(pair<int, int> a1, pair<int, int> a2, pair<int, int> b1, pair<int, int> b2) {
    auto e = [](pair<int, int> s, pair<int, int> t) { return paths(t.first - s.first, t.second - s.second); };
    return (e(a1, b1) * e(a2, b2) - e(a1, b2) * e(a2, b1) % MOD + MOD * MOD) % MOD;
}
// [endregion]
int main() {
    int n, m;
    cin >> n >> m;
    // starts (0,1) and (1,0), ends (n,m+1) and (n+1,m)
    cout << disjointPairs({0, 1}, {1, 0}, {n, m + 1}, {n + 1, m}) << "\n";
}
