#include <bits/stdc++.h>
using namespace std;
using ll = long long;
struct P { ll x, y; };
P operator-(P a, P b) { return {a.x - b.x, a.y - b.y}; }
ll cross(P a, P b) { return a.x * b.y - a.y * b.x; }
ll dot(P a, P b) { return a.x * b.x + a.y * b.y; }
bool operator<(P a, P b) { return a.x != b.x ? a.x < b.x : a.y < b.y; }
bool operator==(P a, P b) { return a.x == b.x && a.y == b.y; }
// positive when d is inside the circle through a, b, c given counter-clockwise; exact
bool inCircle(P a, P b, P c, P d) {
    P u = a - d, v = b - d, w = c - d;
    return (__int128)dot(u, u) * cross(v, w) + (__int128)dot(v, v) * cross(w, u) + (__int128)dot(w, w) * cross(u, v) > 0;
}
vector<P> readPoints() {
    int n;
    cin >> n;
    vector<P> p(n);
    for (P& q : p) cin >> q.x >> q.y;
    return p;
}
int main() {
    auto p = readPoints();
    int n = p.size();
    vector<array<int, 3>> t;
    for (int a = 0; a < n; ++a)
        for (int b = a + 1; b < n; ++b)
            for (int c = b + 1; c < n; ++c) {
                bool ccw = cross(p[b] - p[a], p[c] - p[a]) > 0, empty = true;
                for (int d = 0; d < n; ++d)
                    if (d != a && d != b && d != c) empty &= !inCircle(p[a], p[ccw ? b : c], p[ccw ? c : b], p[d]);
                if (empty) t.push_back({a, b, c});
            }
    cout << t.size() << "\n";
    for (auto [a, b, c] : t) cout << a << " " << b << " " << c << "\n";
}
