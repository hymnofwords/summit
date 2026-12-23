#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    int q;
    cin >> q;
    vector<pair<ll, ll>> l;
    while (q--) {
        int type;
        cin >> type;
        if (type == 1) { ll m, b; cin >> m >> b; l.push_back({m, b}); }
        else {
            ll x, best = LLONG_MAX;
            cin >> x;
            for (auto [m, b] : l) best = min(best, m * x + b);
            if (l.empty()) cout << "EMPTY\n";
            else cout << best << "\n";
        }
    }
}
