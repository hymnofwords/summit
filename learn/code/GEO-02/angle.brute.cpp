#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    int n;
    cin >> n;
    vector<pair<ll, ll>> p(n);
    for (auto& [x, y] : p) cin >> x >> y;
    auto ang = [](pair<ll, ll> a) { long double t = atan2l((long double)a.second, (long double)a.first); return t < 0 ? t + 2 * acosl(-1.0L) : t; };
    for (int i = 0; i < n; ++i)
        for (int j = 0; j + 1 < n; ++j) {
            long double u = ang(p[j]), v = ang(p[j + 1]);
            bool swapThem = fabsl(u - v) > 1e-12L ? u > v : llabs(p[j].first) + llabs(p[j].second) > llabs(p[j + 1].first) + llabs(p[j + 1].second);
            if (swapThem) swap(p[j], p[j + 1]);
        }
    for (auto& [x, y] : p) cout << x << " " << y << "\n";
}
