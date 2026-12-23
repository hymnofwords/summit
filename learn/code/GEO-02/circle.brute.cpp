#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    array<ll, 3> a, b;
    for (auto& v : a) cin >> v;
    for (auto& v : b) cin >> v;
    vector<pair<double, double>> out;
    double dx = b[0] - a[0], dy = b[1] - a[1], r = a[2], s = b[2], d = hypot(dx, dy);
    if (a[0] == b[0] && a[1] == b[1]) {
        cout << (a[2] == b[2] ? -1 : 0) << "\n";
        return 0;
    }
    ll d2 = (a[0] - b[0]) * (a[0] - b[0]) + (a[1] - b[1]) * (a[1] - b[1]);
    ll far = (a[2] + b[2]) * (a[2] + b[2]), near = (a[2] - b[2]) * (a[2] - b[2]);
    if (d2 <= far && d2 >= near) {
        double base = atan2(dy, dx);
        double turn = acos(max(-1.0, min(1.0, (d * d + r * r - s * s) / (2 * r * d))));
        if (d2 == far) turn = 0;
        if (d2 == near) turn = r > s ? 0 : acos(-1.0);
        out.push_back({a[0] + r * cos(base + turn), a[1] + r * sin(base + turn)});
        if (d2 != far && d2 != near) out.push_back({a[0] + r * cos(base - turn), a[1] + r * sin(base - turn)});
    }
    cout << out.size() << "\n" << fixed << setprecision(9);
    for (auto& [x, y] : out) cout << x + 0.0 << " " << y + 0.0 << "\n";
}
