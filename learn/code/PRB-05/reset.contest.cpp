#include <bits/stdc++.h>
using namespace std;
using ll = long long;
// [region snippet]
const ll MOD = 1000000007;
ll power(ll b, ll e) {
    ll r = 1;
    for (; e > 0; e >>= 1, b = b * b % MOD)
        if (e & 1) r = r * b % MOD;
    return r;
}
// levels 0..n-1; an attempt at level i succeeds with probability p[i] / 100, else you fall to level 0
ll expectedAttempts(const vector<int>& p) {
    ll e = 0;                                        // expected attempts to first reach the current level
    for (int chance : p) {
        ll q = chance * power(100, MOD - 2) % MOD;
        e = (e + 1) % MOD * power(q, MOD - 2) % MOD; // e' = (e + 1) / q
    }
    return e;
}
// [endregion]
int main() {
    int n;
    cin >> n;
    vector<int> p(n);
    for (int& x : p) cin >> x;
    cout << expectedAttempts(p) << "\n";
}
