#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    string s, t;
    int n, m;
    cin >> s >> t >> n;
    vector<ll> a(n);
    for (ll& x : a) cin >> x;
    cin >> m;
    vector<ll> b(m);
    for (ll& x : b) cin >> x;
    auto texts = [](const string& u) {
        set<string> r;
        for (int k = 0; k < 1 << u.size(); ++k) {
            string c;
            for (size_t i = 0; i < u.size(); ++i) if (k >> i & 1) c += u[i];
            r.insert(c);
        }
        return r;
    };
    auto rising = [](const vector<ll>& u) {
        vector<vector<ll>> r;
        for (int k = 0; k < 1 << u.size(); ++k) {
            vector<ll> c;
            for (size_t i = 0; i < u.size(); ++i) if (k >> i & 1) c.push_back(u[i]);
            bool ok = true;
            for (size_t i = 1; i < c.size(); ++i) ok &= c[i - 1] < c[i];
            if (ok) r.push_back(c);
        }
        return r;
    };
    set<string> S = texts(s), T = texts(t);
    size_t common = 0;
    for (auto& x : S) if (T.count(x)) common = max(common, x.size());
    auto A = rising(a), B = rising(b);
    size_t len = 0, both = 0;
    for (auto& x : A) len = max(len, x.size());
    ll ways = 0;
    for (auto& x : A) ways += x.size() == len;
    set<vector<ll>> SB(B.begin(), B.end());
    for (auto& x : A) if (SB.count(x)) both = max(both, x.size());
    int hidden = 0;
    for (int k = 0; k < 1 << s.size(); ++k) {
        string c;
        for (size_t i = 0; i < s.size(); ++i) if (k >> i & 1) c += s[i];
        hidden += c == t;
    }
    cout << S.size() - 1 << "\n" << len << " " << ways << "\n" << s.size() + t.size() - common << "\n" << both << " " << hidden << "\n";
}
