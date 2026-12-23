#include <bits/stdc++.h>
using namespace std;

// [region contest]
// descend(value, direction, x, y, step): minimise a convex value(x, y).
// direction(x, y) returns minus a (sub)gradient. Stops when no step along it helps.
template <class Value, class Direction>
double descend(Value value, Direction direction, double x, double y, double step) {
    double best = value(x, y);
    for (int it = 0; it < 100000 && step > 1e-12; ++it) {
        auto [dx, dy] = direction(x, y);
        double len = hypot(dx, dy);
        if (len <= 1e-12) break;
        dx /= len, dy /= len;
        while (step > 1e-12 && value(x + step * dx, y + step * dy) > best - 0.5 * step * len) step /= 2;
        if (step <= 1e-12) break;
        x += step * dx, y += step * dy;
        best = value(x, y);
        step *= 2;
    }
    return best;
}
// [endregion]

int main() {
    int n;
    cin >> n;
    vector<array<double, 3>> h(n);
    double sx = 0, sy = 0, sw = 0;
    for (auto& [x, y, w] : h) {
        cin >> x >> y >> w;
        sx += w * x, sy += w * y, sw += w;
    }
    auto value = [&](double x, double y) {
        double s = 0;
        for (auto& [a, b, w] : h) s += w * hypot(x - a, y - b);
        return s;
    };
    // minus the gradient away from houses; at a house, the pull left over after it is held
    auto direction = [&](double x, double y) {
        double px = 0, py = 0, held = 0;
        for (auto& [a, b, w] : h) {
            double d = hypot(a - x, b - y);
            if (d == 0) held += w;
            else px += w * (a - x) / d, py += w * (b - y) / d;
        }
        double len = hypot(px, py), keep = len > held ? (len - held) / len : 0;
        return pair{px * keep, py * keep};
    };
    double answer = 1e300;
    for (auto& [a, b, w] : h) {   // the best point may be a house itself
        auto [dx, dy] = direction(a, b);
        if (hypot(dx, dy) <= 1e-12) answer = value(a, b);
    }
    if (answer == 1e300) answer = descend(value, direction, sx / sw, sy / sw, 1.0);
    cout << fixed << setprecision(9) << answer << '\n';
}
