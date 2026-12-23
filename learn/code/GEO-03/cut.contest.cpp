#include <bits/stdc++.h>
using namespace std;
using ll = long long;
// [region snippet]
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
// twice-exact area is not available after cutting, so the two parts are returned as real areas
pair<double, double> cutAreas(const vector<Point>& poly, Point a, Point b) {
    double left = 0, right = 0;
    for (int sign : {1, -1}) {
        vector<pair<double, double>> out;
        int n = poly.size();
        for (int i = 0; i < n; ++i) {
            Point p = poly[i], q = poly[(i + 1) % n];
            ll sp = sign * cross(a, b, p), sq = sign * cross(a, b, q);
            if (sp >= 0) out.push_back({p.x, p.y});
            if ((sp > 0 && sq < 0) || (sp < 0 && sq > 0)) {
                double t = (double)sp / (sp - sq);
                out.push_back({p.x + t * (q.x - p.x), p.y + t * (q.y - p.y)});
            }
        }
        double s = 0;
        for (size_t i = 0; i < out.size(); ++i) s += out[i].first * out[(i + 1) % out.size()].second - out[i].second * out[(i + 1) % out.size()].first;
        (sign > 0 ? left : right) = fabs(s) / 2;
    }
    return {left, right};
}
// [endregion]
int main() {
    int n;
    cin >> n;
    vector<Point> p(n);
    for (auto& a : p) cin >> a.x >> a.y;
    Point a, b;
    cin >> a.x >> a.y >> b.x >> b.y;
    auto [l, r] = cutAreas(hull(p), a, b);
    printf("%.3f %.3f\n", l, r);
}
