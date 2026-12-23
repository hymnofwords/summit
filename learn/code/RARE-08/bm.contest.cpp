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
// shortest recurrence s[i] = rec[0] * s[i-1] + rec[1] * s[i-2] + ... for the whole input
vector<ll> berlekampMassey(const vector<ll>& s) {
    vector<ll> c{1}, b{1};                 // current rule and the rule before the last length change
    int len = 0, shift = 1;
    ll oldGap = 1;
    for (int i = 0; i < (int)s.size(); ++i) {
        ll gap = s[i];                     // how far the current rule misses term i
        for (int j = 1; j <= len; ++j) gap = (gap + c[j] * s[i - j]) % MOD;
        if (gap == 0) { ++shift; continue; }
        vector<ll> keep = c;
        ll scale = gap * power(oldGap, MOD - 2) % MOD;
        c.resize(max(c.size(), b.size() + shift), 0);
        for (size_t j = 0; j < b.size(); ++j)
            c[j + shift] = (c[j + shift] + (MOD - scale) * b[j]) % MOD;
        if (2 * len <= i) {                // the rule has to become longer
            len = i + 1 - len;
            b = keep, oldGap = gap, shift = 1;
        } else {
            ++shift;
        }
        c.resize(max(c.size(), (size_t)len + 1), 0);
    }
    vector<ll> rec(len);
    for (int j = 0; j < len; ++j) rec[j] = (MOD - c[j + 1]) % MOD;
    return rec;
}
// [endregion]
int main() {
    int n;
    cin >> n;
    vector<ll> s(n);
    for (ll& x : s) cin >> x, x = (x % MOD + MOD) % MOD;
    vector<ll> rec = berlekampMassey(s);
    cout << rec.size();
    if (2 * rec.size() <= s.size())            // otherwise the rule is not unique
        for (ll x : rec) cout << " " << x;
    cout << "\n";
}
