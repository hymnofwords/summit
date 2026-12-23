#include <bits/stdc++.h>
using namespace std;
using ll = long long;
// [region snippet]
// split the road: dp[i] = min over j < i of dp[j] + (x[i] - x[j])^2 + C, with x increasing
struct Line {
    ll m, b;
    ll at(ll x) const { return m * x + b; }
};
bool useless(Line a, Line b, Line c) {                    // b never wins between a and c
    return (__int128)(c.b - a.b) * (a.m - b.m) <= (__int128)(b.b - a.b) * (a.m - c.m);
}
ll cheapest(const vector<ll>& x, ll C) {                  // x[0] = 0 is the start
    int n = x.size() - 1;
    deque<Line> hull{{0, 0}};                             // slopes decrease from front to back
    ll dp = 0;
    for (int i = 1; i <= n; ++i) {
        while (hull.size() > 1 && hull[0].at(x[i]) >= hull[1].at(x[i])) hull.pop_front();
        dp = x[i] * x[i] + C + hull.front().at(x[i]);
        Line next{-2 * x[i], dp + x[i] * x[i]};
        while (hull.size() > 1 && useless(hull[hull.size() - 2], hull.back(), next)) hull.pop_back();
        hull.push_back(next);
    }
    return dp;
}
// [endregion]
int main() {
    int n;
    ll C;
    cin >> n >> C;
    vector<ll> x(n + 1, 0);
    for (int i = 1; i <= n; ++i) cin >> x[i];
    cout << cheapest(x, C) << "\n";
}
