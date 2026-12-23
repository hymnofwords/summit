#include <bits/stdc++.h>
using namespace std;
using ll = long long;
struct P { ll x, y; };
P operator-(P a, P b) { return {a.x - b.x, a.y - b.y}; }
ll cross(P a, P b) { return a.x * b.y - a.y * b.x; }
ll dot(P a, P b) { return a.x * b.x + a.y * b.y; }
bool operator<(P a, P b) { return a.x != b.x ? a.x < b.x : a.y < b.y; }
bool operator==(P a, P b) { return a.x == b.x && a.y == b.y; }
vector<P> hull(vector<P> p) {                     // counter-clockwise, no collinear corners
    sort(p.begin(), p.end());
    p.erase(unique(p.begin(), p.end()), p.end());
    if (p.size() < 3) return p;
    vector<P> h;
    for (int phase = 0; phase < 2; ++phase) {
        size_t start = h.size();
        for (P q : p) {
            while (h.size() >= start + 2 && cross(h.back() - h[h.size() - 2], q - h[h.size() - 2]) <= 0) h.pop_back();
            h.push_back(q);
        }
        h.pop_back();
        reverse(p.begin(), p.end());
    }
    return h;
}
vector<P> readPoints() {
    int n;
    cin >> n;
    vector<P> p(n);
    for (P& q : p) cin >> q.x >> q.y;
    return p;
}
int main() {
    auto h = hull(readPoints());
    int n = h.size();
    double best = n < 3 ? 0 : 1e18;
    for (int i = 0; i < n && n >= 3; ++i) {
        P e = h[(i + 1) % n] - h[i];
        ll lo = LLONG_MAX, hi = LLONG_MIN, top = 0;
        for (P q : h) {
            lo = min(lo, dot(e, q - h[i])), hi = max(hi, dot(e, q - h[i]));
            top = max(top, cross(e, q - h[i]));
        }
        best = min(best, (double)(hi - lo) * top / dot(e, e));
    }
    printf("%.6f\n", best);
}
