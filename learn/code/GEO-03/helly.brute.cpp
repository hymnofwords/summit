#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using ld = long double;
int main() {
    int n;
    cin >> n;
    vector<array<ll, 3>> g(n);
    vector<pair<ll, ll>> p;
    for (auto& [x, lo, hi] : g) cin >> x >> lo >> hi, p.push_back({x, lo}), p.push_back({x, hi});
    bool line = n == 1;                               // a line that fits can be moved until it touches two gate ends
    for (auto [x1, y1] : p)
        for (auto [x2, y2] : p) {
            if (x1 >= x2) continue;
            bool ok = true;
            for (auto [x, lo, hi] : g) {
                ll y = y1 * (x2 - x1) + (y2 - y1) * (x - x1);
                ok &= lo * (x2 - x1) <= y && y <= hi * (x2 - x1);
            }
            line |= ok;
        }
    ld best = 1e18;
    auto test = [&](ld cx, ld cy) {
        ld r = 0;
        for (auto [x, y] : p) r = max(r, hypotl(x - cx, y - cy));
        best = min(best, r);
    };
    for (auto [ax, ay] : p)
        for (auto [bx, by] : p) {
            test((ax + bx) / 2.0L, (ay + by) / 2.0L);
            for (auto [cx, cy] : p) {
                ld d = 2.0L * ((bx - ax) * (cy - ay) - (by - ay) * (cx - ax));
                if (d == 0) continue;
                ld b2 = (bx - ax) * (bx - ax) + (by - ay) * (by - ay), c2 = (cx - ax) * (cx - ax) + (cy - ay) * (cy - ay);
                test(ax + ((cy - ay) * b2 - (by - ay) * c2) / d, ay + ((bx - ax) * c2 - (cx - ax) * b2) / d);
            }
        }
    cout << line << " " << fixed << setprecision(9) << best << "\n";
}
