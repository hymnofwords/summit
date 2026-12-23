// Build the whole graph and apply Euler: inside regions = E - V + 1.
// A crossing lies on a chord strictly between its ends; points are compared with exact fractions.
#include <iostream>
#include <vector>

struct Frac { long long x, y, d; };  // the point (x/d, y/d), d > 0

int main() {
    int n = 0;
    std::cin >> n;
    std::vector<long long> x(n), y(n);
    for (int i = 0; i < n; ++i) std::cin >> x[i] >> y[i];
    std::vector<Frac> points;
    long long V = n, E = n;  // the points on the circle and the n arcs between them
    auto same = [](Frac p, Frac q) { return p.x * q.d == q.x * p.d && p.y * q.d == q.y * p.d; };
    for (int a = 0; a < n; ++a)
        for (int b = a + 1; b < n; ++b) {
            std::vector<Frac> on;
            for (int c = 0; c < n; ++c)
                for (int d = c + 1; d < n; ++d) {
                    if (c == a || c == b || d == a || d == b) continue;
                    bool c_between = a < c && c < b, d_between = a < d && d < b;
                    if (c_between == d_between) continue;
                    long long rx = x[b] - x[a], ry = y[b] - y[a], sx = x[d] - x[c], sy = y[d] - y[c];
                    long long bottom = rx * sy - ry * sx, t = (x[c] - x[a]) * sy - (y[c] - y[a]) * sx;
                    Frac p{x[a] * bottom + rx * t, y[a] * bottom + ry * t, bottom};
                    if (p.d < 0) p = {-p.x, -p.y, -p.d};
                    bool repeat = false;
                    for (Frac q : on) repeat = repeat || same(p, q);
                    if (!repeat) on.push_back(p);
                }
            E += (long long)on.size() + 1;
            for (Frac p : on) {
                bool known = false;
                for (Frac q : points) known = known || same(p, q);
                if (!known) points.push_back(p);
            }
        }
    V += (long long)points.size();
    std::cout << E - V + 1 << '\n';
}
