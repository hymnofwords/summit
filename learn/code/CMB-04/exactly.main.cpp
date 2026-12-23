#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const ll MOD = 1000000007;
ll power(ll b, ll e) {
    ll r = 1;
    for (b %= MOD; e > 0; e /= 2, b = b * b % MOD) if (e & 1) r = r * b % MOD;
    return r;
}
// [region invert]
// atLeast[k] = sum over all objects of C(number of marked properties, k)
// result[k]  = number of objects with exactly k properties
vector<ll> exactly(const vector<ll>& atLeast) {
    int n = (int)atLeast.size() - 1;
    vector<vector<ll>> c(n + 1, vector<ll>(n + 1, 0));
    for (int i = 0; i <= n; ++i) {
        c[i][0] = 1;
        for (int j = 1; j <= i; ++j) c[i][j] = (c[i - 1][j - 1] + (j < i ? c[i - 1][j] : 0)) % MOD;
    }
    vector<ll> result(n + 1, 0);
    for (int k = 0; k <= n; ++k)
        for (int j = k; j <= n; ++j) {
            ll term = c[j][k] * atLeast[j] % MOD;
            result[k] = (result[k] + ((j - k) % 2 ? MOD - term : term)) % MOD;
        }
    return result;
}
// [endregion]
// [region duels]
// in how many ways can the two teams be paired so that team a wins exactly k duels? (all values differ)
vector<ll> duels(vector<int> a, vector<int> b) {
    int n = (int)a.size();
    sort(a.begin(), a.end());
    sort(b.begin(), b.end());
    vector<ll> chosen(n + 1, 0);                      // chosen[j]: j winning duels fixed, the rest left open
    chosen[0] = 1;
    int weaker = 0;
    for (int i = 0; i < n; ++i) {
        while (weaker < n && b[weaker] < a[i]) ++weaker;
        for (int j = i + 1; j >= 1; --j)              // j - 1 of the weaker opponents are taken already
            chosen[j] = (chosen[j] + chosen[j - 1] * max(0, weaker - (j - 1))) % MOD;
    }
    ll open = 1;
    for (int j = n; j >= 0; --j) chosen[j] = chosen[j] * open % MOD, open = open * (n - j + 1) % MOD;
    return exactly(chosen);
}
// [endregion]
// [region all]
// each day card i arrives with probability weight[i] / total; expected days until every card has arrived
ll expectedAll(const vector<int>& weight) {
    int total = accumulate(weight.begin(), weight.end(), 0);
    vector<ll> sign(total + 1, 0);                    // sign[s] = sum over subsets of weight s of (-1)^(size + 1)
    sign[0] = MOD - 1;
    for (int w : weight)
        for (int s = total; s >= w; --s) sign[s] = (sign[s] + MOD - sign[s - w]) % MOD;
    ll days = 0;
    for (int s = 1; s <= total; ++s) days = (days + sign[s] * total % MOD * power(s, MOD - 2)) % MOD;
    return days;
}
// [endregion]
int main() {
    int n, m;
    cin >> n;
    vector<int> a(n), b(n);
    for (int& x : a) cin >> x;
    for (int& x : b) cin >> x;
    cin >> m;
    vector<int> w(m);
    for (int& x : w) cin >> x;
    for (ll x : duels(a, b)) cout << x << " ";
    cout << "\n" << expectedAll(w) << "\n";
}
