#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    int m;
    cin >> m;
    vector<array<double, 3>> h = {{1, 0, 10}, {-1, 0, 10}, {0, 1, 10}, {0, -1, 10}};   // a x + b y <= c
    while (m--) {
        double x1, y1, x2, y2;
        cin >> x1 >> y1 >> x2 >> y2;
        double a = y2 - y1, b = x1 - x2;
        h.push_back({a, b, a * x1 + b * y1});
    }
    vector<pair<double, double>> v;
    for (size_t i = 0; i < h.size(); ++i)
        for (size_t j = i + 1; j < h.size(); ++j) {
            double det = h[i][0] * h[j][1] - h[i][1] * h[j][0];
            if (fabs(det) < 1e-12) continue;
            double x = (h[i][2] * h[j][1] - h[i][1] * h[j][2]) / det, y = (h[i][0] * h[j][2] - h[i][2] * h[j][0]) / det;
            bool ok = true;
            for (auto& g : h) ok &= g[0] * x + g[1] * y <= g[2] + 1e-9;
            if (ok) v.push_back({x, y});
        }
    double cx = 0, cy = 0, s = 0;
    for (auto [x, y] : v) cx += x / v.size(), cy += y / v.size();
    sort(v.begin(), v.end(), [&](auto a, auto b) { return atan2(a.second - cy, a.first - cx) < atan2(b.second - cy, b.first - cx); });
    for (size_t i = 0; i < v.size(); ++i) s += v[i].first * v[(i + 1) % v.size()].second - v[i].second * v[(i + 1) % v.size()].first;
    printf("%.3f\n", fabs(s) / 2);
}
