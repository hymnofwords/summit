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
// [endregion]
int main() {
    int n, q;
    cin >> n >> q;
    MonotoneHull hull;
    for (int i = 0; i < n; ++i) {
        ll m, b;
        cin >> m >> b;
        hull.add({m, b});
    }
    while (q--) {
        ll x;
        cin >> x;
        cout << hull.query(x) << "\n";
    }
}
