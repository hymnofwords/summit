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
    int n, m;
    cin >> n;
    vector<Point> a(n);
    for (auto& v : a) cin >> v.x >> v.y;
    cin >> m;
    vector<Point> b(m), all;
    for (auto& v : b) cin >> v.x >> v.y;
    for (auto u : a)
        for (auto v : b) all.push_back({u.x + v.x, u.y + v.y});
    for (auto v : hull(all)) cout << v.x << " " << v.y << "\n";
}
