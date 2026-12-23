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
// h: convex, counter-clockwise, at least 3 corners. Is q inside or on the boundary?
bool inConvex(const vector<Point>& h, Point q) {
    int n = h.size();
    if (cross(h[0], h[1], q) < 0 || cross(h[0], h[n - 1], q) > 0) return false;   // outside the fan
    int lo = 1, hi = n - 1;                                     // the wedge h[0], h[lo], h[hi] holds q
    while (hi - lo > 1) {
        int mid = (lo + hi) / 2;
        if (cross(h[0], h[mid], q) >= 0) lo = mid;
        else hi = mid;
    }
    return cross(h[lo], h[hi], q) >= 0;
}
// [endregion]
int main() {
    int n;
    cin >> n;
    vector<Point> p(n);
    for (auto& a : p) cin >> a.x >> a.y;
    auto h = hull(p);
    int q;
    cin >> q;
    while (q--) {
        Point a;
        cin >> a.x >> a.y;
        cout << (inConvex(h, a) ? "YES" : "NO") << "\n";
    }
}
