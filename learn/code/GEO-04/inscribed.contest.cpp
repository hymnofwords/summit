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
struct V { double x, y; };
V operator-(V a, V b) { return {a.x - b.x, a.y - b.y}; }
V operator+(V a, V b) { return {a.x + b.x, a.y + b.y}; }
V operator*(V a, double t) { return {a.x * t, a.y * t}; }
double cr(V a, V b) { return a.x * b.y - a.y * b.x; }
double area(const vector<V>& p) {
    double s = 0;
    for (size_t i = 0; i < p.size(); ++i) s += cr(p[i], p[(i + 1) % p.size()]);
    return fabs(s) / 2;
}
vector<V> clip(const vector<V>& poly, V a, V d) {          // keep the left side of the line a + t d
    vector<V> out;
    for (size_t i = 0; i < poly.size(); ++i) {
        V p = poly[i], q = poly[(i + 1) % poly.size()];
        double sp = cr(d, p - a), sq = cr(d, q - a);
        if (sp >= -1e-9) out.push_back(p);
        if ((sp > 1e-9 && sq < -1e-9) || (sp < -1e-9 && sq > 1e-9)) out.push_back(p + (q - p) * (sp / (sp - sq)));
    }
    return out;
}
// radius of the largest circle inside a convex polygon: binary search, then test for room
double inscribedRadius(const vector<P>& h) {
    if (h.size() < 3) return 0;
    double lo = 0, hi = 100;
    for (int step = 0; step < 60; ++step) {
        double r = (lo + hi) / 2;
        vector<V> room{{-100, -100}, {100, -100}, {100, 100}, {-100, 100}};
        for (size_t i = 0; i < h.size() && !room.empty(); ++i) {
            V a{(double)h[i].x, (double)h[i].y}, b{(double)h[(i + 1) % h.size()].x, (double)h[(i + 1) % h.size()].y};
            V d = b - a;
            V in{-d.y / hypot(d.x, d.y), d.x / hypot(d.x, d.y)};   // unit normal pointing inside
            room = clip(room, a + in * r, d);                     // the edge pushed inwards by r
        }
        (room.empty() ? hi : lo) = r;
    }
    return lo;
}
// [endregion]
int main() {
    printf("%.5f\n", inscribedRadius(hull(readPoints())));
}
