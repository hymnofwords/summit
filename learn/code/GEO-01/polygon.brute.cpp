#include <bits/stdc++.h>
using namespace std;
struct Q { long long x, y; };
int where(const vector<Q>& v, long long px, long long py) {
    long double total = 0, pi = acos(-1.0L);
    for (size_t i = 0; i < v.size(); ++i) {
        Q a = v[i], b = v[(i + 1) % v.size()];
        long long side = (b.x - a.x) * (py - a.y) - (b.y - a.y) * (px - a.x);
        if (side == 0 && (px - a.x) * (px - b.x) <= 0 && (py - a.y) * (py - b.y) <= 0) return 0;
        long double d = atan2l(b.y - py, b.x - px) - atan2l(a.y - py, a.x - px);
        while (d > pi) d -= 2 * pi;
        while (d <= -pi) d += 2 * pi;
        total += d;
    }
    return fabsl(total) > pi ? 1 : -1;
}
int main() {
    int n;
    cin >> n;
    vector<Q> v(n);
    for (auto& [x, y] : v) cin >> x >> y;
    long long px, py;
    cin >> px >> py;
    long long area = 0;          // trapezoids under each edge
    for (int i = 0; i < n; ++i) area += (v[(i + 1) % n].x - v[i].x) * (v[(i + 1) % n].y + v[i].y);
    cout << llabs(area) << " " << where(v, px, py) << "\n";
}
