#include <bits/stdc++.h>
using namespace std;
using ll = long long;
struct Point { ll x, y; };
ll cross(Point o, Point a, Point b) { return (a.x - o.x) * (b.y - o.y) - (a.y - o.y) * (b.x - o.x); }
vector<Point> hull(vector<Point> p) {                  // counter-clockwise, no collinear points
    sort(p.begin(), p.end(), [](Point a, Point b) { return a.x != b.x ? a.x < b.x : a.y < b.y; });
    p.erase(unique(p.begin(), p.end(), [](Point a, Point b) { return a.x == b.x && a.y == b.y; }), p.end());
    if (p.size() < 3) return p;
    vector<Point> h;
    for (int pass = 0; pass < 2; ++pass) {
        size_t start = h.size();
        for (Point q : p) {
            while (h.size() >= start + 2 && cross(h[h.size() - 2], h.back(), q) <= 0) h.pop_back();
            h.push_back(q);
        }
        h.pop_back();
        reverse(p.begin(), p.end());
    }
    return h;
}
int main() {
    int n;
    cin >> n;
    vector<Point> p(n);
    for (auto& a : p) cin >> a.x >> a.y;
    Point a, b;
    cin >> a.x >> a.y >> b.x >> b.y;
    auto h = hull(p);
    double res[2];
    for (int side = 0; side < 2; ++side) {                      // gather corners and crossings, then take their hull
        int sign = side == 0 ? 1 : -1;
        vector<pair<double, double>> v;
        for (size_t i = 0; i < h.size(); ++i) {
            Point s = h[i], t = h[(i + 1) % h.size()];
            ll x = sign * cross(a, b, s), y = sign * cross(a, b, t);
            if (x >= 0) v.push_back({s.x, s.y});
            if (x * y < 0) { double f = (double)x / (x - y); v.push_back({s.x + f * (t.x - s.x), s.y + f * (t.y - s.y)}); }
        }
        double cx = 0, cy = 0, area = 0;
        for (auto [x, y] : v) cx += x / v.size(), cy += y / v.size();
        sort(v.begin(), v.end(), [&](auto u, auto w) { return atan2(u.second - cy, u.first - cx) < atan2(w.second - cy, w.first - cx); });
        for (size_t i = 0; i < v.size(); ++i) area += v[i].first * v[(i + 1) % v.size()].second - v[i].second * v[(i + 1) % v.size()].first;
        res[side] = fabs(area) / 2;
    }
    printf("%.3f %.3f\n", res[0], res[1]);
}
