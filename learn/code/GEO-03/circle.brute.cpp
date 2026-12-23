#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    ll r, x, y, s;
    cin >> r >> x >> y >> s;
    ll d2 = x * x + y * y;
    int k;
    if (d2 == 0) k = r == s ? -1 : 0;
    else if (d2 > (r + s) * (r + s) || d2 < (r - s) * (r - s)) k = 0;
    else if (d2 == (r + s) * (r + s) || d2 == (r - s) * (r - s)) k = 1;
    else k = 2;
    cout << k << "\n";
    if (k <= 0) return 0;
    double d = sqrt((double)d2), base = atan2((double)y, (double)x), ang = acos(max(-1.0, min(1.0, (r * r + d2 - s * s) / (2.0 * r * d))));
    vector<pair<double, double>> out = {{r * cos(base + ang), r * sin(base + ang)}};
    if (k == 2) out.push_back({r * cos(base - ang), r * sin(base - ang)});
    sort(out.begin(), out.end(), [](auto a, auto b) { return pair(llround(a.first * 1000), llround(a.second * 1000)) < pair(llround(b.first * 1000), llround(b.second * 1000)); });
    for (auto [px, py] : out) printf("%.3f %.3f\n", fabs(px) < 5e-4 ? 0.0 : px, fabs(py) < 5e-4 ? 0.0 : py);
}
