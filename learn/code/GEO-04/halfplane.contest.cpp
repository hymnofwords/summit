#include <bits/stdc++.h>
using namespace std;
using ll = long long;
// [region snippet]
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
struct Half { V a, d; };                                   // keep the left side of a + t d
bool outside(const Half& h, V p) { return cr(h.d, p - h.a) < -1e-9; }
V meet(const Half& s, const Half& t) { return s.a + s.d * (cr(t.a - s.a, t.d) / cr(s.d, t.d)); }
// the polygon common to all half-planes, in O(n log n); they must include a bounding box
vector<V> intersect(vector<Half> h) {
    auto lower = [](V d) { return d.y < 0 || (d.y == 0 && d.x < 0); };
    sort(h.begin(), h.end(), [&](const Half& s, const Half& t) {
        if (lower(s.d) != lower(t.d)) return !lower(s.d);
        double c = cr(s.d, t.d);
        if (c != 0) return c > 0;
        return cr(s.d, t.a - s.a) < 0;                     // same direction: the tighter one first
    });
    vector<Half> q(h.size());
    int head = 0, tail = 0;                                // q[head, tail) is the deque
    for (size_t i = 0; i < h.size(); ++i) {
        if (i && lower(h[i].d) == lower(h[i - 1].d) && cr(h[i].d, h[i - 1].d) == 0) continue;
        while (tail - head > 1 && outside(h[i], meet(q[tail - 1], q[tail - 2]))) --tail;
        while (tail - head > 1 && outside(h[i], meet(q[head], q[head + 1]))) ++head;
        if (tail > head && fabs(cr(h[i].d, q[tail - 1].d)) < 1e-12) return {};   // opposite and disjoint
        q[tail++] = h[i];
    }
    while (tail - head > 2 && outside(q[head], meet(q[tail - 1], q[tail - 2]))) --tail;
    while (tail - head > 2 && outside(q[tail - 1], meet(q[head], q[head + 1]))) ++head;
    if (tail - head < 3) return {};
    vector<V> out;
    for (int i = head; i < tail; ++i) out.push_back(meet(q[i], q[i + 1 < tail ? i + 1 : head]));
    return out;
}
// [endregion]
int main() {
    int n;
    cin >> n;
    vector<Half> h{{{-10, -10}, {20, 0}}, {{10, -10}, {0, 20}}, {{10, 10}, {-20, 0}}, {{-10, 10}, {0, -20}}};
    while (n--) {
        double a, b, c, d;
        cin >> a >> b >> c >> d;
        h.push_back({{a, b}, {c - a, d - b}});
    }
    printf("%.6f\n", area(intersect(h)));
}
