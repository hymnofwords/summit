#include <bits/stdc++.h>
using namespace std;
using ll = long long;
// [region snippet]
struct Fenwick {
    vector<ll> t;
    explicit Fenwick(int n) : t(n + 1, 0) {}
    void add(int i, ll v) { for (++i; i < (int)t.size(); i += i & -i) t[i] += v; }
    ll sum(int i) const { ll s = 0; for (; i > 0; i -= i & -i) s += t[i]; return s; }
};
// horizontal segments {y, x1, x2}, vertical segments {x, y1, y2}, endpoints included: number of crossing pairs
ll countCrossings(const vector<array<ll, 3>>& hs, const vector<array<ll, 3>>& vs) {
    vector<ll> ys;
    for (auto& h : hs) ys.push_back(h[0]);
    sort(ys.begin(), ys.end());
    ys.erase(unique(ys.begin(), ys.end()), ys.end());
    auto at = [&](ll y) { return int(lower_bound(ys.begin(), ys.end(), y) - ys.begin()); };
    vector<array<ll, 4>> events;                                 // {x, kind, a, b}
    for (auto& [y, x1, x2] : hs) events.push_back({x1, 0, y, 0}), events.push_back({x2, 2, y, 0});
    for (auto& [x, y1, y2] : vs) events.push_back({x, 1, y1, y2});
    sort(events.begin(), events.end());                          // at equal x: open, then ask, then close
    Fenwick active(ys.size());
    ll total = 0;
    for (auto& [x, kind, a, b] : events) {
        if (kind == 0) active.add(at(a), 1);
        else if (kind == 2) active.add(at(a), -1);
        else {
            int lo = at(a), hi = int(upper_bound(ys.begin(), ys.end(), b) - ys.begin());
            total += active.sum(hi) - active.sum(lo);
        }
    }
    return total;
}
// [endregion]
int main() {
    int n, m;
    cin >> n >> m;
    vector<array<ll, 3>> hs(n), vs(m);
    for (auto& [y, a, b] : hs) cin >> y >> a >> b;
    for (auto& [x, a, b] : vs) cin >> x >> a >> b;
    cout << countCrossings(hs, vs) << "\n";
}
