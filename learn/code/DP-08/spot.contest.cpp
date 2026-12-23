#include <bits/stdc++.h>
using namespace std;
using ll = long long;
// [region snippet]
struct Line {
    ll m, b;
    ll at(ll x) const { return m * x + b; }
};
// lines arrive with slopes that never increase, queries with x that never decrease
struct MonotoneHull {
    deque<Line> q;
    static bool useless(Line a, Line b, Line c) {          // b is never strictly below both a and c
        return (__int128)(c.b - a.b) * (a.m - b.m) <= (__int128)(b.b - a.b) * (a.m - c.m);
    }
    void add(Line l) {
        if (!q.empty() && q.back().m == l.m) {
            if (q.back().b <= l.b) return;
            q.pop_back();
        }
        while (q.size() >= 2 && useless(q[q.size() - 2], q.back(), l)) q.pop_back();
        q.push_back(l);
    }
    ll query(ll x) {
        while (q.size() >= 2 && q[1].at(x) <= q[0].at(x)) q.pop_front();
        return q[0].at(x);
    }
};
// split the values into consecutive blocks; a block costs (its sum)^2 + c
ll cheapestSplit(const vector<ll>& a, ll c) {
    MonotoneHull hull;
    ll prefix = 0, dp = 0;
    hull.add({0, 0});
    for (ll x : a) {
        prefix += x;                                    // never decreases: values are not negative
        dp = hull.query(prefix) + prefix * prefix + c;
        hull.add({-2 * prefix, dp + prefix * prefix});
    }
    return dp;
}
// [endregion]
int main() {
    int n;
    ll c;
    cin >> n >> c;
    vector<ll> a(n);
    for (auto& x : a) cin >> x;
    cout << cheapestSplit(a, c) << "\n";
}
