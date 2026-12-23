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
// convex polygons, counter-clockwise: the set of all a + b
vector<Point> minkowski(vector<Point> a, vector<Point> b) {
    auto lowest = [](vector<Point>& p) {                         // start both at the bottom-most corner
        rotate(p.begin(), min_element(p.begin(), p.end(), [](Point u, Point v) { return u.y != v.y ? u.y < v.y : u.x < v.x; }), p.end());
    };
    lowest(a), lowest(b);
    int n = a.size(), m = b.size();
    vector<Point> sum;
    for (int i = 0, j = 0; i < n || j < m;) {
        sum.push_back({a[i % n].x + b[j % m].x, a[i % n].y + b[j % m].y});
        Point ea = {a[(i + 1) % n].x - a[i % n].x, a[(i + 1) % n].y - a[i % n].y};
        Point eb = {b[(j + 1) % m].x - b[j % m].x, b[(j + 1) % m].y - b[j % m].y};
        ll turn = ea.x * eb.y - ea.y * eb.x;                     // which edge has the smaller angle
        bool takeA = j >= m || (i < n && turn >= 0), takeB = i >= n || (j < m && turn <= 0);
        i += takeA, j += takeB;                                 // parallel edges are taken together
    }
    return sum;
}
// [endregion]
int main() {
    int n, m;
    cin >> n;
    vector<Point> a(n);
    for (auto& v : a) cin >> v.x >> v.y;
    cin >> m;
    vector<Point> b(m);
    for (auto& v : b) cin >> v.x >> v.y;
    auto s = hull(minkowski(hull(a), hull(b)));
    for (auto v : s) cout << v.x << " " << v.y << "\n";
}
