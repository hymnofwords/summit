#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using ld = long double;
// vertical strips between all special x: inside a strip no two arcs cross
int main() {
    int n;
    cin >> n;
    vector<array<ld, 3>> d(n);
    vector<ld> xs;
    for (auto& [x, y, r] : d) cin >> x >> y >> r, xs.push_back(x - r), xs.push_back(x + r);
    for (auto [x, y, r] : d)
        for (auto [u, v, s] : d) {
            ld q = hypotl(u - x, v - y);
            if (q == 0 || q > r + s || q < fabsl(r - s)) continue;
            ld a = (r * r - s * s + q * q) / (2 * q), h = sqrtl(max((ld)0, r * r - a * a));
            ld px = x + a * (u - x) / q;
            xs.push_back(px + h * (v - y) / q), xs.push_back(px - h * (v - y) / q);
        }
    sort(xs.begin(), xs.end());
    vector<ld> area(n + 2, 0);
    for (size_t i = 0; i + 1 < xs.size(); ++i) {
        ld a = xs[i], b = xs[i + 1], m = (a + b) / 2;
        if (b - a < 1e-13L) continue;
        auto half = [&](const array<ld, 3>& c, ld from, ld to) {   // integral of sqrt(r^2 - (x - cx)^2)
            auto F = [&](ld x) {
                ld t = clamp((x - c[0]) / c[2], (ld)-1, (ld)1);
                return c[2] * c[2] / 2 * (t * sqrtl(1 - t * t) + asinl(t));
            };
            return F(to) - F(from);
        };
        vector<tuple<ld, int, int>> ev;
        for (int k = 0; k < n; ++k) {
            ld w = d[k][2] * d[k][2] - (m - d[k][0]) * (m - d[k][0]);
            if (w <= 0) continue;
            ev.push_back({d[k][1] - sqrtl(w), 0, k}), ev.push_back({d[k][1] + sqrtl(w), 1, k});
        }
        sort(ev.begin(), ev.end());
        int open = 0;
        for (auto [y, type, k] : ev) {
            if (type == 0) area[++open] -= d[k][1] * (b - a) - half(d[k], a, b);
            if (type == 1) area[open--] += d[k][1] * (b - a) + half(d[k], a, b);
        }
    }
    cout << fixed << setprecision(9) << area[1];
    for (int k = 1; k <= n; ++k) cout << " " << max(area[k], (ld)0);
    cout << "\n";
}
