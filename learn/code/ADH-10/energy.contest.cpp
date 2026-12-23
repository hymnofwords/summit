#include <bits/stdc++.h>
using namespace std;
using ll = long long;
// [region snippet]
// smallest starting energy that lets you do every task; task = (energy needed, energy change)
ll minStart(vector<pair<ll, ll>> t) {
    sort(t.begin(), t.end(), [](const auto& x, const auto& y) {
        bool gx = x.second >= 0, gy = y.second >= 0;
        if (gx != gy) return gx;                                    // gaining tasks first
        if (gx) return x.first < y.first;                           // the easiest gain first
        return x.first + x.second > y.first + y.second;             // losses: keep the most in reserve
    });
    ll start = 0, change = 0;
    for (auto [need, delta] : t) {
        start = max(start, need - change);
        change += delta;
    }
    return start;
}
// [endregion]
int main() {
    int n;
    cin >> n;
    vector<pair<ll, ll>> t(n);
    for (auto& [a, d] : t) cin >> a >> d;
    cout << minStart(t) << "\n";
}
