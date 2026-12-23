#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const ll MOD = 1000000007;
ll power(ll b, ll e) {
    ll r = 1;
    for (; e > 0; e >>= 1, b = b * b % MOD)
        if (e & 1) r = r * b % MOD;
    return r;
}
// slow and certain: try every length and solve the linear equations
vector<ll> slowRule(const vector<ll>& s) {
    int n = s.size();
    for (int len = 0;; ++len) {
        vector<vector<ll>> m;
        for (int i = len; i < n; ++i) {
            vector<ll> row;
            for (int j = 1; j <= len; ++j) row.push_back(s[i - j]);
            row.push_back(s[i]);
            m.push_back(row);
        }
        vector<int> pivot;
        int rank = 0;
        for (int col = 0; col < len && rank < (int)m.size(); ++col) {
            int p = rank;
            while (p < (int)m.size() && m[p][col] == 0) ++p;
            if (p == (int)m.size()) continue;
            swap(m[p], m[rank]);
            ll inv = power(m[rank][col], MOD - 2);
            for (ll& x : m[rank]) x = x * inv % MOD;
            for (int r = 0; r < (int)m.size(); ++r)
                if (r != rank && m[r][col]) {
                    ll f = m[r][col];
                    for (int c = 0; c <= len; ++c) m[r][c] = (m[r][c] + (MOD - f) * m[rank][c]) % MOD;
                }
            pivot.push_back(col), ++rank;
        }
        bool ok = true;
        for (int r = rank; r < (int)m.size(); ++r) ok &= m[r][len] == 0;
        if (!ok) continue;
        vector<ll> rec(len, 0);
        for (int r = 0; r < rank; ++r) rec[pivot[r]] = m[r][len];
        return rec;
    }
}
int main() {
    int n;
    ll k;
    cin >> n >> k;
    vector<ll> s(n);
    for (ll& x : s) cin >> x, x = (x % MOD + MOD) % MOD;
    vector<ll> rec = slowRule(s), t = s;
    while ((ll)t.size() <= k) {
        ll next = 0;
        for (size_t j = 0; j < rec.size(); ++j) next = (next + rec[j] * t[t.size() - 1 - j]) % MOD;
        t.push_back(next);
    }
    cout << t[k] << "\n";
}
