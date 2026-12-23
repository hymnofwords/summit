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
    auto h = hull(p);
    int q;
    cin >> q;
    while (q--) {
        Point a;
        cin >> a.x >> a.y;
        bool in = true;
        for (size_t i = 0; i < h.size(); ++i) in &= cross(h[i], h[(i + 1) % h.size()], a) >= 0;
        cout << (in ? "YES" : "NO") << "\n";
    }
}
