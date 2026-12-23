#include <bits/stdc++.h>
using namespace std;
using ll = long long;
struct V { double x, y; };
V operator-(V a, V b) { return {a.x - b.x, a.y - b.y}; }
V operator+(V a, V b) { return {a.x + b.x, a.y + b.y}; }
V operator*(V a, double t) { return {a.x * t, a.y * t}; }
double cr(V a, V b) { return a.x * b.y - a.y * b.x; }
double area(const vector<V>& p) {
    double s = 0;
    for (size_t i = 0; i < p.size(); ++i) s += cr(p[i], p[(i + 1) % p.size()]);
    return fabs(s) / 2;
}
vector<V> clip(const vector<V>& poly, V a, V d) {          // keep the left side of the line a + t d
    vector<V> out;
    for (size_t i = 0; i < poly.size(); ++i) {
        V p = poly[i], q = poly[(i + 1) % poly.size()];
        double sp = cr(d, p - a), sq = cr(d, q - a);
        if (sp >= -1e-9) out.push_back(p);
        if ((sp > 1e-9 && sq < -1e-9) || (sp < -1e-9 && sq > 1e-9)) out.push_back(p + (q - p) * (sp / (sp - sq)));
    }
    return out;
}
int main() {
    int n;
    cin >> n;
    vector<V> poly{{-10, -10}, {10, -10}, {10, 10}, {-10, 10}};
    while (n--) {
        double a, b, c, d;
        cin >> a >> b >> c >> d;
        poly = clip(poly, {a, b}, {c - a, d - b});
    }
    printf("%.6f\n", area(poly));
}
