#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    int k, q, m;
    cin >> k;
    vector<ll> c(k);
    ll g = 0;
    for (ll& x : c) cin >> x, g = gcd(g, x);
    const int L = 3000;
    vector<char> can(L, 0);
    can[0] = 1;
    for (int i = 1; i < L; ++i) for (ll x : c) if (x <= i && can[i - x]) can[i] = 1;
    cin >> q;
    while (q--) {
        ll x;
        cin >> x;
        cout << (can[x] ? "YES" : "NO") << " ";
    }
    cout << "\n";
    if (g > 1) cout << "-1 -1\n";
    else {
        int last = -1, cnt = 0;
        for (int i = 0; i < L; ++i) if (!can[i]) last = i, ++cnt;
        cout << last << " " << cnt << "\n";
    }
    string d;
    cin >> m >> d;
    // walk through all allowed texts in order of length, then value, carrying only the remainder
    vector<pair<string, int>> level{{"", 0}};
    for (int len = 1; len <= m + 1; ++len) {
        vector<pair<string, int>> next;
        set<int> seen;
        for (auto& [t, r] : level) for (char ch : d) {
            if (t.empty() && ch == '0') continue;
            int to = (r * 10 + ch - '0') % m;
            if (to == 0) { cout << t + ch << "\n"; return 0; }
            if (seen.insert(to).second) next.push_back({t + ch, to});
        }
        level = next;
    }
    cout << "-1\n";
}
