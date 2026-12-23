#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    int n, c;
    cin >> n >> c;
    vector<pair<int, ll>> items(n);
    for (auto& [w, v] : items) cin >> w >> v;
    for (int skip = 0; skip < n; ++skip) {
        ll best = 0;
        for (int mask = 0; mask < (1 << n); ++mask) {
            if (mask >> skip & 1) continue;
            ll w = 0, v = 0;
            for (int i = 0; i < n; ++i)
                if (mask >> i & 1) w += items[i].first, v += items[i].second;
            if (w <= c) best = max(best, v);
        }
        cout << best << " ";
    }
    cout << "\n";
}
