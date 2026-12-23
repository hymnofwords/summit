#include <bits/stdc++.h>
using namespace std;
using ll = long long;
// [region snippet]
// area covered by at least one rectangle {x1, y1, x2, y2}
ll unionArea(const vector<array<ll, 4>>& r) {
    vector<ll> ys;
    for (auto& a : r) ys.push_back(a[1]), ys.push_back(a[3]);
    sort(ys.begin(), ys.end());
    ys.erase(unique(ys.begin(), ys.end()), ys.end());
    int m = (int)ys.size() - 1;                                  // elementary strips between consecutive y values
    if (m < 1) return 0;
    vector<int> cover(4 * m, 0);
    vector<ll> length(4 * m, 0);                                 // covered height inside each node
    auto update = [&](auto&& self, int v, int l, int rr, int a, int b, int d) -> void {
        if (b <= l || rr <= a) return;
        if (a <= l && rr <= b) cover[v] += d;
        else {
            int mid = (l + rr) / 2;
            self(self, 2 * v, l, mid, a, b, d);
            self(self, 2 * v + 1, mid, rr, a, b, d);
        }
        if (cover[v] > 0) length[v] = ys[rr] - ys[l];
        else length[v] = rr - l == 1 ? 0 : length[2 * v] + length[2 * v + 1];
    };
    vector<array<ll, 4>> events;                                 // {x, +1 or -1, y1, y2}
    for (auto& [x1, y1, x2, y2] : r) events.push_back({x1, 1, y1, y2}), events.push_back({x2, -1, y1, y2});
    sort(events.begin(), events.end());
    ll area = 0, last = 0;
    for (auto& [x, d, y1, y2] : events) {
        area += length[1] * (x - last);                          // the strip since the previous event
        last = x;
        int a = int(lower_bound(ys.begin(), ys.end(), y1) - ys.begin());
        int b = int(lower_bound(ys.begin(), ys.end(), y2) - ys.begin());
        update(update, 1, 0, m, a, b, d);
    }
    return area;
}
// [endregion]
int main() {
    int n;
    cin >> n;
    vector<array<ll, 4>> r(n);
    for (auto& [a, b, c, d] : r) cin >> a >> b >> c >> d;
    cout << unionArea(r) << "\n";
}
