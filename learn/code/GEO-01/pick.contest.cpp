#include <bits/stdc++.h>
using namespace std;
// [region snippet]
using ll = long long;
struct P { ll x, y; };
P operator-(P a, P b) { return {a.x - b.x, a.y - b.y}; }
ll cross(P a, P b) { return a.x * b.y - a.y * b.x; }
ll dot(P a, P b) { return a.x * b.x + a.y * b.y; }
// twice the signed area: positive when the corners go counter-clockwise
ll doubledArea(const vector<P>& v) {
    ll s = 0;
    for (size_t i = 0; i < v.size(); ++i) s += cross(v[i], v[(i + 1) % v.size()]);
    return s;
}
// 1 inside, 0 on the boundary, -1 outside
int locate(const vector<P>& v, P p) {
    bool inside = false;
    for (size_t i = 0; i < v.size(); ++i) {
        P a = v[i], b = v[(i + 1) % v.size()];
        ll side = cross(b - a, p - a);
        if (side == 0 && min(a.x, b.x) <= p.x && p.x <= max(a.x, b.x) && min(a.y, b.y) <= p.y && p.y <= max(a.y, b.y))
            return 0;
        if ((a.y > p.y) != (b.y > p.y) && (side > 0) == (b.y > a.y)) inside = !inside;   // the ray to the right is crossed
    }
    return inside ? 1 : -1;
}
// lattice points strictly inside a simple polygon with lattice corners (Pick)
ll interiorPoints(const vector<P>& v) {
    ll boundary = 0;
    for (size_t i = 0; i < v.size(); ++i) {
        P e = v[(i + 1) % v.size()] - v[i];
        boundary += gcd(llabs(e.x), llabs(e.y));       // lattice steps along this edge
    }
    return (llabs(doubledArea(v)) - boundary + 2) / 2;
}
// [endregion]
int main() {
    int n;
    cin >> n;
    vector<P> v(n);
    for (auto& [x, y] : v) cin >> x >> y;
    cout << interiorPoints(v) << "\n";
}
