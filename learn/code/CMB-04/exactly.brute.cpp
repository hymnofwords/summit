#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const ll MOD = 1000000007;
ll power(ll b, ll e) {
    ll r = 1;
    for (b %= MOD; e > 0; e /= 2, b = b * b % MOD) if (e & 1) r = r * b % MOD;
    return r;
}
int main() {
    int n, m;
    cin >> n;
    vector<int> a(n), b(n);
    for (int& x : a) cin >> x;
    for (int& x : b) cin >> x;
    cin >> m;
    vector<int> w(m);
    for (int& x : w) cin >> x;
    vector<ll> r(n + 1, 0);
    sort(b.begin(), b.end());
    do {
        int k = 0;
        for (int i = 0; i < n; ++i) k += a[i] > b[i];
        ++r[k];
    } while (next_permutation(b.begin(), b.end()));
    for (ll x : r) cout << x << " ";
    int total = accumulate(w.begin(), w.end(), 0), full = (1 << m) - 1;
    vector<ll> e(1 << m, 0);                          // expected days from a set of owned cards
    for (int s = full - 1; s >= 0; --s) {
        ll sum = total, miss = 0;
        for (int i = 0; i < m; ++i) if (!(s >> i & 1)) sum = (sum + w[i] * e[s | 1 << i]) % MOD, miss += w[i];
        e[s] = sum * power(miss, MOD - 2) % MOD;
    }
    cout << "\n" << e[0] << "\n";
}
