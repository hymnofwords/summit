#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    int n, m;
    cin >> n >> m;
    vector<pair<ll, ll>> p(n);
    for (auto& [x, y] : p) cin >> x >> y;
    while (m--) {
        ll a, b, best = LLONG_MAX;
        cin >> a >> b;
        for (auto [x, y] : p) best = min(best, (a - x) * (a - x) + (b - y) * (b - y));
        cout << best << " ";
    }
    cout << "\n";
}
