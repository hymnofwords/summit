#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    int n, m;
    cin >> n >> m;
    vector<int> p(n);
    for (int& x : p) cin >> x;
    vector<pair<int, int>> e(m);
    for (auto& [u, v] : e) cin >> u >> v;
    ll best = 0;
    for (int mask = 0; mask < (1 << n); ++mask) {
        bool ok = true;
        for (auto [u, v] : e)
            if (mask >> u & 1) ok &= mask >> v & 1;
        if (!ok) continue;
        ll s = 0;
        for (int i = 0; i < n; ++i)
            if (mask >> i & 1) s += p[i];
        best = max(best, s);
    }
    cout << best << "\n";
}
