#include <bits/stdc++.h>
using namespace std;
using ll = long long;
// [region xor]
// cheapest pair between two sorted ranges that agree on all bits above b
ll cheapest(const vector<ll>& a, int l1, int r1, int l2, int r2, int b) {
    if (b < 0) return a[l1] ^ a[l2];
    auto cut = [&](int l, int r) {                    // first index in [l, r) with bit b set
        return (int)(partition_point(a.begin() + l, a.begin() + r, [&](ll v) { return !(v >> b & 1); }) - a.begin());
    };
    int m1 = cut(l1, r1), m2 = cut(l2, r2);
    ll best = LLONG_MAX;
    if (l1 < m1 && l2 < m2) best = min(best, cheapest(a, l1, m1, l2, m2, b - 1));
    if (m1 < r1 && m2 < r2) best = min(best, cheapest(a, m1, r1, m2, r2, b - 1));
    if (best != LLONG_MAX) return best;               // some pair agrees on bit b
    return l1 < m1 ? cheapest(a, l1, m1, m2, r2, b - 1) : cheapest(a, m1, r1, l2, m2, b - 1);
}
// total of a cheapest network when the road between i and j costs a[i] ^ a[j]; a is sorted
ll xorTree(const vector<ll>& a, int l, int r, int b) {
    if (r - l <= 1 || b < 0) return 0;
    int m = (int)(partition_point(a.begin() + l, a.begin() + r, [&](ll v) { return !(v >> b & 1); }) - a.begin());
    ll total = xorTree(a, l, m, b - 1) + xorTree(a, m, r, b - 1);
    if (l < m && m < r) total += cheapest(a, l, m, m, r, b - 1);   // exactly one road joins the halves
    return total;
}
// [endregion]
struct Dsu {
    vector<int> p;
    explicit Dsu(int n) : p(n) { iota(p.begin(), p.end(), 0); }
    int find(int x) { return p[x] == x ? x : p[x] = find(p[x]); }
    bool unite(int a, int b) { a = find(a), b = find(b); return a != b && (p[a] = b, true); }
};
// [region taxi]
// at most 4n roads that contain a cheapest network for the taxi distance |dx| + |dy|
vector<array<ll, 3>> taxiCandidates(vector<ll> x, vector<ll> y) {
    int n = (int)x.size();
    vector<array<ll, 3>> roads;
    vector<int> order(n);
    iota(order.begin(), order.end(), 0);
    for (int turn = 0; turn < 4; ++turn) {
        sort(order.begin(), order.end(), [&](int i, int j) { return x[i] + y[i] < x[j] + y[j]; });
        map<ll, int> waiting;                         // key -y: towns that still look for a partner
        for (int i : order) {
            for (auto it = waiting.lower_bound(-y[i]); it != waiting.end(); it = waiting.erase(it)) {
                int j = it->second;
                ll dx = x[i] - x[j], dy = y[i] - y[j];
                if (dy > dx) break;                   // i is outside j's slice of 45 degrees
                roads.push_back({dx + dy, i, j});
            }
            waiting[-y[i]] = i;
        }
        for (int i = 0; i < n; ++i) {                 // next slice: swap the axes, then mirror
            if (turn & 1) x[i] = -x[i];
            else swap(x[i], y[i]);
        }
    }
    return roads;
}
// [endregion]
ll taxiTree(const vector<ll>& x, const vector<ll>& y) {
    auto roads = taxiCandidates(x, y);
    sort(roads.begin(), roads.end());
    Dsu d((int)x.size());
    ll total = 0;
    for (auto& [w, i, j] : roads) if (d.unite((int)i, (int)j)) total += w;
    return total;
}
int main() {
    int n;
    cin >> n;
    vector<ll> a(n), x(n), y(n);
    for (ll& v : a) cin >> v;
    for (int i = 0; i < n; ++i) cin >> x[i] >> y[i];
    sort(a.begin(), a.end());
    cout << xorTree(a, 0, n, 29) << " " << taxiTree(x, y) << "\n";
}
