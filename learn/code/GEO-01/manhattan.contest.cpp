#include <bits/stdc++.h>
using namespace std;
// [region snippet]
using ll = long long;
// largest |x1 - x2| + |y1 - y2| over all pairs, in linear time
ll farthestManhattan(const vector<pair<ll, ll>>& pts) {
    ll hiU = LLONG_MIN, loU = LLONG_MAX, hiV = LLONG_MIN, loV = LLONG_MAX;
    for (auto [x, y] : pts) {
        ll u = x + y, v = x - y;                       // turn the picture by 45 degrees
        hiU = max(hiU, u), loU = min(loU, u);
        hiV = max(hiV, v), loV = min(loV, v);
    }
    return max(hiU - loU, hiV - loV);
}
// [endregion]
int main() {
    int n;
    cin >> n;
    vector<pair<ll, ll>> pts(n);
    for (auto& [x, y] : pts) cin >> x >> y;
    cout << farthestManhattan(pts) << "\n";
}
