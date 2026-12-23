#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    int n, m;
    cin >> n >> m;
    vector<ll> p(n);
    for (auto& x : p) cin >> x;
    vector<pair<int, int>> needs(m);
    for (auto& [a, b] : needs) cin >> a >> b, --a, --b;
    ll best = 0;
    for (int mask = 0; mask < (1 << n); ++mask) {
        bool ok = true;
        for (auto [a, b] : needs) ok = ok && (!(mask >> a & 1) || (mask >> b & 1));
        if (!ok) continue;
        ll total = 0;
        for (int i = 0; i < n; ++i)
            if (mask >> i & 1) total += p[i];
        best = max(best, total);
    }
    cout << best << "\n";
}
