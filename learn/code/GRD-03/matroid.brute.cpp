#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    int n;
    cin >> n;
    vector<pair<ll, ll>> a(n);
    for (auto& [w, x] : a) cin >> w >> x;
    ll best = 0;
    for (int mask = 0; mask < (1 << n); ++mask) {
        bool ok = true;
        for (int sub = mask; sub && ok; sub = (sub - 1) & mask) {
            ll v = 0;
            for (int i = 0; i < n; ++i)
                if (sub >> i & 1) v ^= a[i].second;
            ok = v != 0;
        }
        if (!ok) continue;
        ll s = 0;
        for (int i = 0; i < n; ++i)
            if (mask >> i & 1) s += a[i].first;
        best = max(best, s);
    }
    cout << best << "\n";
}
