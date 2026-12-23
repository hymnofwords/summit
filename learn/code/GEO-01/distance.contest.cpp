#include <bits/stdc++.h>
using namespace std;
// [region snippet]
using ll = long long;
struct P { ll x, y; };
P operator-(P a, P b) { return {a.x - b.x, a.y - b.y}; }
ll cross(P a, P b) { return a.x * b.y - a.y * b.x; }
ll dot(P a, P b) { return a.x * b.x + a.y * b.y; }
// distance from p to the closed segment ab
double toSegment(P p, P a, P b) {
    P ab = b - a, ap = p - a;
    if (dot(ab, ap) <= 0) return hypot(double(ap.x), double(ap.y));          // before a
    P bp = p - b;
    if (dot(ab, bp) >= 0) return hypot(double(bp.x), double(bp.y));          // after b
    return fabs(double(cross(ab, ap))) / hypot(double(ab.x), double(ab.y));  // height of the triangle
}
// [endregion]
int main() {
    P p, a, b;
    cin >> p.x >> p.y >> a.x >> a.y >> b.x >> b.y;
    printf("%.9f\n", toSegment(p, a, b));
}
