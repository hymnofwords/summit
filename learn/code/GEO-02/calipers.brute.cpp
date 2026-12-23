#include <bits/stdc++.h>
using namespace std;
using ll = long long;
struct P {
    ll x, y;
    bool operator<(const P& o) const { return x != o.x ? x < o.x : y < o.y; }
    bool operator==(const P& o) const { return x == o.x && y == o.y; }
};
// twice the signed area of triangle o, a, b: positive for a left turn
ll cross(P o, P a, P b) { return (a.x - o.x) * (b.y - o.y) - (a.y - o.y) * (b.x - o.x); }
int main() {
    int n;
    cin >> n;
    vector<P> p(n);
    for (auto& a : p) cin >> a.x >> a.y;
    ll far = 0;
    for (auto& a : p)
        for (auto& b : p) far = max(far, (a.x - b.x) * (a.x - b.x) + (a.y - b.y) * (a.y - b.y));
    double wide = 1e300;
    bool any = false;
    for (auto& a : p)
        for (auto& b : p) {
            if (a == b) continue;
            ll top = 0, bottom = 0;
            for (auto& c : p) top = max(top, cross(a, b, c)), bottom = min(bottom, cross(a, b, c));
            if (bottom < 0) continue;                                // only lines along the hull boundary
            any = true;
            wide = min(wide, top / hypot(double(b.x - a.x), double(b.y - a.y)));
        }
    cout << far << " " << fixed << setprecision(9) << (any ? wide : 0.0) << "\n";
}
