#include <bits/stdc++.h>
using namespace std;
using ll = long long;
// [region road]
struct Gate { ll x, lo, hi; };                        // a vertical gate from (x, lo) to (x, hi)
// can one straight line pass through three gates?  a.x < b.x < c.x
bool threeFit(const Gate& a, const Gate& b, const Gate& c) {
    ll whole = c.x - a.x, first = b.x - a.x, rest = c.x - b.x;
    ll low = a.lo * rest + c.lo * first, high = a.hi * rest + c.hi * first;
    return b.lo * whole <= high && low <= b.hi * whole;   // the reachable part at b.x meets the gate
}
bool oneLineForAll(vector<Gate> g) {
    sort(g.begin(), g.end(), [](const Gate& a, const Gate& b) { return a.x < b.x; });
    int n = (int)g.size();
    for (int i = 0; i < n; ++i)
        for (int j = i + 1; j < n; ++j)
            for (int k = j + 1; k < n; ++k)
                if (!threeFit(g[i], g[j], g[k])) return false;
    return true;
}
// [endregion]
// [region mast]
struct P { double x, y; };
double dist(P a, P b) { return hypot(a.x - b.x, a.y - b.y); }
// radius of the smallest circle around three points
double radiusOfThree(P a, P b, P c) {
    double u = dist(b, c), v = dist(c, a), w = dist(a, b);
    if (u < v) swap(u, v);
    if (u < w) swap(u, w);                            // u is the longest side
    if (u * u >= v * v + w * w - 1e-9) return u / 2;  // right or obtuse, or on one line
    double twiceArea = fabs((b.x - a.x) * (c.y - a.y) - (b.y - a.y) * (c.x - a.x));
    return u * v * w / (2 * twiceArea);
}
double smallestReach(const vector<P>& p) {
    int n = (int)p.size();
    double best = 0;
    for (int i = 0; i < n; ++i)
        for (int j = i; j < n; ++j)
            for (int k = j; k < n; ++k) best = max(best, radiusOfThree(p[i], p[j], p[k]));
    return best;
}
// [endregion]
int main() {
    int n;
    cin >> n;
    vector<Gate> g(n);
    for (auto& [x, lo, hi] : g) cin >> x >> lo >> hi;
    vector<P> p;
    for (auto& [x, lo, hi] : g) p.push_back({(double)x, (double)lo}), p.push_back({(double)x, (double)hi});
    cout << (oneLineForAll(g) ? 1 : 0) << " " << fixed << setprecision(9) << smallestReach(p) << "\n";
}
