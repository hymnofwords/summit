#include <bits/stdc++.h>
using namespace std;
using ll = long long;
// [region snippet]
using Pt = array<ll, 2>;
// static k-d tree stored in the array itself: the median of each range is its root
struct KdTree {
    vector<Pt> p;
    explicit KdTree(vector<Pt> pts) : p(pts) { build(0, p.size(), 0); }
    void build(int l, int r, int axis) {
        if (r - l <= 1) return;
        int m = (l + r) / 2;
        nth_element(p.begin() + l, p.begin() + m, p.begin() + r,
                    [axis](const Pt& a, const Pt& b) { return a[axis] < b[axis]; });
        build(l, m, 1 - axis), build(m + 1, r, 1 - axis);
    }
    void search(int l, int r, int axis, Pt q, ll& best) const {
        if (l >= r) return;
        int m = (l + r) / 2;
        ll dx = q[0] - p[m][0], dy = q[1] - p[m][1];
        best = min(best, dx * dx + dy * dy);
        ll gap = q[axis] - p[m][axis];                     // signed distance to the splitting line
        if (gap <= 0) {
            search(l, m, 1 - axis, q, best);
            if (gap * gap < best) search(m + 1, r, 1 - axis, q, best);
        } else {
            search(m + 1, r, 1 - axis, q, best);
            if (gap * gap < best) search(l, m, 1 - axis, q, best);
        }
    }
    ll nearest2(Pt q) const {
        ll best = LLONG_MAX;
        search(0, p.size(), 0, q, best);
        return best;
    }
};
// [endregion]
int main() {
    int n, m;
    cin >> n >> m;
    vector<Pt> p(n);
    for (auto& a : p) cin >> a[0] >> a[1];
    KdTree t(p);
    while (m--) {
        Pt q;
        cin >> q[0] >> q[1];
        cout << t.nearest2(q) << " ";
    }
    cout << "\n";
}
