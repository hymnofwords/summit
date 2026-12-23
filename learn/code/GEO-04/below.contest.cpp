#include <bits/stdc++.h>
using namespace std;
using ll = long long;
// [region snippet]
struct P { ll x, y; };
P operator-(P a, P b) { return {a.x - b.x, a.y - b.y}; }
ll cross(P a, P b) { return a.x * b.y - a.y * b.x; }
ll dot(P a, P b) { return a.x * b.x + a.y * b.y; }
bool operator<(P a, P b) { return a.x != b.x ? a.x < b.x : a.y < b.y; }
bool operator==(P a, P b) { return a.x == b.x && a.y == b.y; }
struct Seg { P l, r; int id; };                          // l.x < r.x, segments never touch
struct Lower {
    using is_transparent = void;
    bool operator()(const Seg& a, const Seg& b) const {      // is a below b where both exist?
        if (a.id == b.id) return false;
        if (a.l.x >= b.l.x) return cross(b.r - b.l, a.l - b.l) < 0;
        return cross(a.r - a.l, b.l - a.l) > 0;
    }
    bool operator()(const Seg& s, P q) const { return cross(s.r - s.l, q - s.l) > 0; }  // q above s
    bool operator()(P q, const Seg& s) const { return cross(s.r - s.l, q - s.l) < 0; }  // q below s
};
// for each query point, the segment directly below it, or -1: offline sweep from left to right
vector<int> segmentBelow(const vector<Seg>& s, const vector<P>& q) {
    vector<array<ll, 3>> ev;                                 // x, kind (0 add, 1 ask, 2 remove), index
    for (size_t i = 0; i < s.size(); ++i) ev.push_back({s[i].l.x, 0, (ll)i}), ev.push_back({s[i].r.x, 2, (ll)i});
    for (size_t i = 0; i < q.size(); ++i) ev.push_back({q[i].x, 1, (ll)i});
    sort(ev.begin(), ev.end());
    set<Seg, Lower> active;
    vector<int> out(q.size(), -1);
    for (auto [x, kind, i] : ev) {
        if (kind == 0) active.insert(s[i]);
        else if (kind == 2) active.erase(s[i]);
        else {
            auto it = active.lower_bound(q[i]);             // first segment not below the point
            if (it != active.begin()) out[i] = prev(it)->id;
        }
    }
    return out;
}
// [endregion]
int main() {
    int n, m;
    cin >> n >> m;
    vector<Seg> s(n);
    for (int i = 0; i < n; ++i) cin >> s[i].l.x >> s[i].l.y >> s[i].r.x >> s[i].r.y, s[i].id = i;
    vector<P> q(m);
    for (P& p : q) cin >> p.x >> p.y;
    for (int a : segmentBelow(s, q)) cout << a << " ";
    cout << "\n";
}
