#include <bits/stdc++.h>
using namespace std;
using ll = long long;
// [region snippet]
struct D { double x, y; };
struct Circle { D c; double r; };
bool holds(Circle k, D p) { return hypot(p.x - k.c.x, p.y - k.c.y) <= k.r + 1e-7; }
Circle two(D a, D b) { return {{(a.x + b.x) / 2, (a.y + b.y) / 2}, hypot(a.x - b.x, a.y - b.y) / 2}; }
Circle three(D a, D b, D c) {                                    // the circle through three corners
    double bx = b.x - a.x, by = b.y - a.y, cx = c.x - a.x, cy = c.y - a.y;
    double d = 2 * (bx * cy - by * cx);
    if (fabs(d) < 1e-12) {                                       // on one line: take the widest pair
        Circle best = two(a, b);
        for (Circle k : {two(a, c), two(b, c)})
            if (k.r > best.r) best = k;
        return best;
    }
    double ux = (cy * (bx * bx + by * by) - by * (cx * cx + cy * cy)) / d;
    double uy = (bx * (cx * cx + cy * cy) - cx * (bx * bx + by * by)) / d;
    return {{a.x + ux, a.y + uy}, hypot(ux, uy)};
}
Circle smallestCircle(vector<D> p) {                             // Welzl, written as three loops
    shuffle(p.begin(), p.end(), mt19937(12345));
    Circle k{p[0], 0};
    for (size_t i = 1; i < p.size(); ++i) {
        if (holds(k, p[i])) continue;
        k = {p[i], 0};                                           // p[i] must be on the circle
        for (size_t j = 0; j < i; ++j) {
            if (holds(k, p[j])) continue;
            k = two(p[i], p[j]);                                 // and so must p[j]
            for (size_t m = 0; m < j; ++m)
                if (!holds(k, p[m])) k = three(p[i], p[j], p[m]);
        }
    }
    return k;
}
// [endregion]
int main() {
    int n;
    cin >> n;
    vector<D> p(n);
    for (auto& a : p) cin >> a.x >> a.y;
    printf("%.4f\n", smallestCircle(p).r);
}
