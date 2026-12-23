#include <bits/stdc++.h>
using namespace std;
using ll = long long;
// [region snippet]
struct D { double x, y; };
// keep the part of the polygon on the left of (or on) the directed line a -> b
vector<D> clip(const vector<D>& poly, D a, D b) {
    vector<D> out;
    auto side = [&](D p) { return (b.x - a.x) * (p.y - a.y) - (b.y - a.y) * (p.x - a.x); };
    for (size_t i = 0; i < poly.size(); ++i) {
        D p = poly[i], q = poly[(i + 1) % poly.size()];
        double sp = side(p), sq = side(q);
        if (sp >= 0) out.push_back(p);
        if (sp * sq < 0) {                                       // the edge crosses the line
            double t = sp / (sp - sq);
            out.push_back({p.x + t * (q.x - p.x), p.y + t * (q.y - p.y)});
        }
    }
    return out;
}
double area(const vector<D>& p) {
    double s = 0;
    for (size_t i = 0; i < p.size(); ++i) s += p[i].x * p[(i + 1) % p.size()].y - p[i].y * p[(i + 1) % p.size()].x;
    return s / 2;
}
// area of the intersection of half-planes (left of each line), inside the box |x|, |y| <= limit
double intersectionArea(const vector<array<D, 2>>& lines, double limit) {
    vector<D> poly = {{-limit, -limit}, {limit, -limit}, {limit, limit}, {-limit, limit}};
    for (auto& l : lines) poly = clip(poly, l[0], l[1]);
    return area(poly);
}
// [endregion]
int main() {
    int m;
    cin >> m;
    vector<array<D, 2>> lines(m);
    for (auto& l : lines) cin >> l[0].x >> l[0].y >> l[1].x >> l[1].y;
    printf("%.3f\n", intersectionArea(lines, 10));
}
