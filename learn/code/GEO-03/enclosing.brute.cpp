#include <bits/stdc++.h>
using namespace std;
using ll = long long;
struct D { double x, y; };
int main() {
    int n;
    cin >> n;
    vector<D> p(n);
    for (auto& a : p) cin >> a.x >> a.y;
    double best = 1e18;
    auto trial = [&](double x, double y) {
        double r = 0;
        for (auto& q : p) r = max(r, hypot(q.x - x, q.y - y));
        best = min(best, r);
    };
    for (int i = 0; i < n; ++i) {
        trial(p[i].x, p[i].y);
        for (int j = 0; j < i; ++j) {
            trial((p[i].x + p[j].x) / 2, (p[i].y + p[j].y) / 2);
            for (int k = 0; k < j; ++k) {
                double bx = p[j].x - p[i].x, by = p[j].y - p[i].y, cx = p[k].x - p[i].x, cy = p[k].y - p[i].y, d = 2 * (bx * cy - by * cx);
                if (fabs(d) < 1e-12) continue;
                trial(p[i].x + (cy * (bx * bx + by * by) - by * (cx * cx + cy * cy)) / d, p[i].y + (bx * (cx * cx + cy * cy) - cx * (bx * bx + by * by)) / d);
            }
        }
    }
    printf("%.4f\n", best);
}
