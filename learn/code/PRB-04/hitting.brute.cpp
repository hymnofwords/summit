#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const ll MOD = 1000000007;
ll power(ll b, ll e) {
    ll r = 1;
    for (b %= MOD; e > 0; e >>= 1, b = b * b % MOD)
        if (e & 1) r = r * b % MOD;
    return r;
}
ll inverse(ll a) { return power(a, MOD - 2); }
// independent check: integer system deg*h - sum(h of neighbours) = deg, solved by Cramer's rule with exact determinants
ll det(const vector<vector<ll>>& a) {
    int n = a.size();
    vector<int> p(n);
    iota(p.begin(), p.end(), 0);
    ll total = 0;
    do {
        ll term = 1;
        int inv = 0;
        for (int i = 0; i < n; ++i) {
            term *= a[i][p[i]];
            for (int j = i + 1; j < n; ++j) inv += p[i] > p[j];
        }
        total += inv % 2 ? -term : term;
    } while (next_permutation(p.begin(), p.end()));
    return total;
}
int main() {
    int n, e;
    cin >> n >> e;
    int k = n - 1;
    vector<vector<ll>> a(k, vector<ll>(k, 0));
    vector<ll> b(k, 0);
    while (e--) {
        int x, y;
        cin >> x >> y;
        for (int s = 0; s < 2; ++s, swap(x, y)) {
            if (x == n - 1) continue;
            ++a[x][x], ++b[x];
            if (y != n - 1) --a[x][y];
        }
    }
    ll d = det(a);
    for (int i = 0; i < k; ++i) a[i][0] = b[i];
    ll top = det(a);
    cout << (top % MOD + MOD) % MOD * inverse((d % MOD + MOD) % MOD) % MOD << "\n";
}
