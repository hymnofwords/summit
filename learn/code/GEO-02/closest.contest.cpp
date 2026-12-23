#include <bits/stdc++.h>
using namespace std;
using ll = long long;
// [region snippet]
// smallest squared distance between two of the points (n >= 2), sweeping left to right
ll closestPair(vector<pair<ll, ll>> p) {
    sort(p.begin(), p.end());
    ll best = LLONG_MAX;
    set<pair<ll, ll>> strip;                                     // (y, x) of points still close enough in x
    size_t left = 0;
    for (auto [x, y] : p) {
        ll reach = (ll)ceill(sqrtl((long double)best));          // no square root of an answer is ever compared
        while (p[left].first < x - reach) strip.erase({p[left].second, p[left].first}), ++left;
        for (auto it = strip.lower_bound({y - reach, LLONG_MIN}); it != strip.end() && it->first <= y + reach; ++it) {
            ll dx = x - it->second, dy = y - it->first;
            best = min(best, dx * dx + dy * dy);
        }
        if (best == 0) return 0;                                 // a repeated point: nothing can be closer
        strip.insert({y, x});
    }
    return best;
}
// [endregion]
int main() {
    int n;
    cin >> n;
    vector<pair<ll, ll>> p(n);
    for (auto& [x, y] : p) cin >> x >> y;
    cout << closestPair(p) << "\n";
}
