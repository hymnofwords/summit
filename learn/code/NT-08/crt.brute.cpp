#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using u64 = unsigned long long;
using u128 = unsigned __int128;
int main() {
    int k;
    cin >> k;
    vector<pair<ll, ll>> eq(k);
    ll l = 1;
    for (auto& [r, m] : eq) cin >> r >> m, l = lcm(l, m);
    for (ll x = 0; x < l; ++x) {
        bool ok = true;
        for (auto [r, m] : eq) ok &= x % m == r % m;
        if (ok) { cout << x << " " << l << "\n"; return 0; }
    }
    cout << "-1 -1\n";
}
