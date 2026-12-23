#include <bits/stdc++.h>
using namespace std;
using ll = long long;
// [region snippet]
struct Rect { int x1, y1, x2, y2; };
// area covered by at least one rectangle: sweep x, keep the covered length in y
ll unionArea(const vector<Rect>& r) {
    vector<int> ys;
    vector<array<int, 4>> ev;                              // x, y1, y2, +1 or -1
    for (auto& q : r) {
        ys.push_back(q.y1), ys.push_back(q.y2);
        ev.push_back({q.x1, q.y1, q.y2, 1}), ev.push_back({q.x2, q.y1, q.y2, -1});
    }
    sort(ys.begin(), ys.end());
    ys.erase(unique(ys.begin(), ys.end()), ys.end());
    sort(ev.begin(), ev.end());
    int m = ys.size() - 1;
    if (m < 1) return 0;
    vector<int> count(4 * m, 0);
    vector<ll> len(4 * m, 0);
    auto update = [&](auto&& self, int node, int l, int rr, int a, int b, int v) -> void {
        if (b <= ys[l] || ys[rr] <= a) return;
        if (a <= ys[l] && ys[rr] <= b) count[node] += v;
        else {
            int mid = (l + rr) / 2;
            self(self, 2 * node, l, mid, a, b, v), self(self, 2 * node + 1, mid, rr, a, b, v);
        }
        if (count[node]) len[node] = ys[rr] - ys[l];          // fully covered here
        else len[node] = rr - l == 1 ? 0 : len[2 * node] + len[2 * node + 1];
    };
    ll total = 0;
    int last = ev[0][0];
    for (auto& [x, a, b, v] : ev) {
        total += len[1] * (x - last), last = x;
        update(update, 1, 0, m, a, b, v);
    }
    return total;
}
// [endregion]
int main() {
    int n;
    cin >> n;
    vector<Rect> r(n);
    for (auto& q : r) cin >> q.x1 >> q.y1 >> q.x2 >> q.y2;
    cout << unionArea(r) << "\n";
}
