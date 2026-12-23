#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    int n, m;
    cin >> n >> m;
    vector<ll> val(n);
    for (ll& x : val) cin >> x;
    vector<pair<int, int>> needs(m);
    for (auto& [a, b] : needs) cin >> a >> b;
    ll best = 0;
    for (int mask = 0; mask < (1 << n); ++mask) {
        bool ok = true;
        for (auto [a, b] : needs) ok &= !(mask >> a & 1) || (mask >> b & 1);
        ll sum = 0;
        for (int i = 0; i < n; ++i)
            if (mask >> i & 1) sum += val[i];
        if (ok) best = max(best, sum);
    }
    cout << best << "\n";
}
