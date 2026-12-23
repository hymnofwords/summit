#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    double a, b, c, d;
    cin >> a >> b >> c >> d;
    double k = acos(-1.0) / 180;
    auto unit = [&](double lat, double lon) { return array<double, 3>{cos(lat * k) * cos(lon * k), cos(lat * k) * sin(lon * k), sin(lat * k)}; };
    auto u = unit(a, b), v = unit(c, d);
    double s = 0;
    for (int i = 0; i < 3; ++i) s += (u[i] - v[i]) * (u[i] - v[i]);
    printf("%.4f\n", 2 * 6371 * asin(min(1.0, sqrt(s) / 2)));
}
