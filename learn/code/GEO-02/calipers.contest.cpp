#include <bits/stdc++.h>
using namespace std;
using ll = long long;
// [region snippet]
struct P {
    ll x, y;
    bool operator<(const P& o) const { return x != o.x ? x < o.x : y < o.y; }
    bool operator==(const P& o) const { return x == o.x && y == o.y; }
};
// twice the signed area of triangle o, a, b: positive for a left turn
ll cross(P o, P a, P b) { return (a.x - o.x) * (b.y - o.y) - (a.y - o.y) * (b.x - o.x); }
// hull vertices counter-clockwise from the leftmost-lowest point, no three collinear (monotone chain)
vector<P> convexHull(vector<P> p) {
    sort(p.begin(), p.end());
    p.erase(unique(p.begin(), p.end()), p.end());
    int n = p.size();
    if (n < 3) return p;
    vector<P> h;
    for (int i = 0; i < n; ++i) {                                // lower chain, left to right
        while (h.size() > 1 && cross(h[h.size() - 2], h.back(), p[i]) <= 0) h.pop_back();
        h.push_back(p[i]);
    }
    size_t lower = h.size();
    for (int i = n - 2; i >= 0; --i) {                           // upper chain, right to left
        while (h.size() > lower && cross(h[h.size() - 2], h.back(), p[i]) <= 0) h.pop_back();
        h.push_back(p[i]);
    }
    h.pop_back();                                                // the start appears twice
    return h;
}
// largest squared distance between two points, by walking two pointers around the hull
ll diameter2(const vector<P>& h) {
    int n = h.size();
    auto d2 = [](P a, P b) { return (a.x - b.x) * (a.x - b.x) + (a.y - b.y) * (a.y - b.y); };
    if (n < 3) return n < 2 ? 0 : d2(h[0], h[1]);
    ll best = 0;
    for (int i = 0, j = 1; i < n; ++i) {
        P a = h[i], b = h[(i + 1) % n];
        while (cross(a, b, h[(j + 1) % n]) > cross(a, b, h[j])) j = (j + 1) % n;   // farthest from edge ab
        best = max({best, d2(a, h[j]), d2(b, h[j])});
    }
    return best;
}
// smallest distance between two parallel lines that hold every point between them
double width(const vector<P>& h) {
    int n = h.size();
    if (n < 3) return 0;
    double best = 1e300;
    for (int i = 0, j = 1; i < n; ++i) {
        P a = h[i], b = h[(i + 1) % n];
        while (cross(a, b, h[(j + 1) % n]) > cross(a, b, h[j])) j = (j + 1) % n;
        best = min(best, cross(a, b, h[j]) / hypot(double(b.x - a.x), double(b.y - a.y)));
    }
    return best;
}
// [endregion]
int main() {
    int n;
    cin >> n;
    vector<P> p(n);
    for (auto& a : p) cin >> a.x >> a.y;
    auto h = convexHull(p);
    cout << diameter2(h) << " " << fixed << setprecision(9) << width(h) << "\n";
}
