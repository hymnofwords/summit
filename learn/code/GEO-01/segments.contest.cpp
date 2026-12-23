#include <bits/stdc++.h>
using namespace std;
// [region snippet]
using ll = long long;
struct P { ll x, y; };
P operator-(P a, P b) { return {a.x - b.x, a.y - b.y}; }
ll cross(P a, P b) { return a.x * b.y - a.y * b.x; }
ll dot(P a, P b) { return a.x * b.x + a.y * b.y; }
int sign(ll v) { return (v > 0) - (v < 0); }
bool onBox(P a, P b, P p) {
    return min(a.x, b.x) <= p.x && p.x <= max(a.x, b.x) && min(a.y, b.y) <= p.y && p.y <= max(a.y, b.y);
}
// do the closed segments ab and cd share a point?
bool intersect(P a, P b, P c, P d) {
    int o1 = sign(cross(b - a, c - a)), o2 = sign(cross(b - a, d - a));
    int o3 = sign(cross(d - c, a - c)), o4 = sign(cross(d - c, b - c));
    if (o1 * o2 < 0 && o3 * o4 < 0) return true;                 // they cross properly
    return (o1 == 0 && onBox(a, b, c)) || (o2 == 0 && onBox(a, b, d)) ||
           (o3 == 0 && onBox(c, d, a)) || (o4 == 0 && onBox(c, d, b));
}
// [endregion]
int main() {
    P a, b, c, d;
    cin >> a.x >> a.y >> b.x >> b.y >> c.x >> c.y >> d.x >> d.y;
    cout << (intersect(a, b, c, d) ? "YES" : "NO") << "\n";
}
