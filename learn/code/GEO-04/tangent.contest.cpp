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
vector<P> hull(vector<P> p) {                     // counter-clockwise, no collinear corners
    sort(p.begin(), p.end());
    p.erase(unique(p.begin(), p.end()), p.end());
    if (p.size() < 3) return p;
    vector<P> h;
    for (int phase = 0; phase < 2; ++phase) {
        size_t start = h.size();
        for (P q : p) {
            while (h.size() >= start + 2 && cross(h.back() - h[h.size() - 2], q - h[h.size() - 2]) <= 0) h.pop_back();
            h.push_back(q);
        }
        h.pop_back();
        reverse(p.begin(), p.end());
    }
    return h;
}
vector<P> readPoints() {
    int n;
    cin >> n;
    vector<P> p(n);
    for (P& q : p) cin >> q.x >> q.y;
    return p;
}
// the largest dot product with d over a convex polygon (ccw, no collinear corners), in O(log n)
struct Extreme {
    vector<P> h, normal;                                  // outward normal of every edge
    explicit Extreme(vector<P> poly) : h(poly) {
        for (size_t i = 0; i < h.size(); ++i) {
            P e = h[(i + 1) % h.size()] - h[i];
            normal.push_back({e.y, -e.x});
        }
    }
    bool before(P a, P b) const {                         // angle order starting at the first normal
        P s = normal[0];
        auto half = [&](P v) { return cross(s, v) < 0 || (cross(s, v) == 0 && dot(s, v) < 0); };
        if (half(a) != half(b)) return half(b);
        return cross(a, b) > 0;
    }
    ll query(P d) const {
        if (h.size() < 3) {
            ll best = LLONG_MIN;
            for (P q : h) best = max(best, dot(q, d));
            return best;
        }
        size_t i = lower_bound(normal.begin(), normal.end(), d, [&](P a, P b) { return before(a, b); }) - normal.begin();
        return dot(h[i % h.size()], d);                   // the corner where the normals pass d
    }
};
// [endregion]
int main() {
    Extreme e(hull(readPoints()));
    int q;
    cin >> q;
    while (q--) {
        P d;
        cin >> d.x >> d.y;
        cout << e.query(d) << " ";
    }
    cout << "\n";
}
