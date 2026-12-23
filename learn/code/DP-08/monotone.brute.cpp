#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    int n, q;
    cin >> n >> q;
    vector<pair<ll, ll>> l(n);
    for (auto& [m, b] : l) cin >> m >> b;
    while (q--) {
        ll x, best = LLONG_MAX;
        cin >> x;
        for (auto [m, b] : l) best = min(best, m * x + b);
        cout << best << "\n";
    }
}
