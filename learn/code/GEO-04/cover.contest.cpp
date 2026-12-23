#include <bits/stdc++.h>
using namespace std;
using ll = long long;
// [region snippet]
struct P { ll x, y; };
P operator-(P a, P b) { return {a.x - b.x, a.y - b.y}; }
ll cross(P a, P b) { return a.x * b.y - a.y * b.x; }
ll dot(P a, P b) { return a.x * b.x + a.y * b.y; }
bool operator<(P a, P b) { return a.x != b.x ? a.x < b.x : a.y < b.y; }
bool operator==(P a, P b) { return a.x == b.x && a.y == b.y; }
vector<P> readPoints() {
    int n;
    cin >> n;
    vector<P> p(n);
    for (P& q : p) cin >> q.x >> q.y;
    return p;
}
// most points inside some closed disk of radius r: rotate a disk touching each point
int maxCovered(const vector<P>& p, int r) {
    const double TAU = 2 * numbers::pi, eps = 1e-9;
    int best = 0;
    for (P a : p) {
        vector<pair<double, int>> ev;
        int inside = 0;
        for (P b : p) {
            ll d2 = dot(b - a, b - a);
            if (d2 == 0) { ++inside; continue; }                // a itself and its copies
            if (d2 > 4LL * r * r) continue;
            double mid = atan2(b.y - a.y, b.x - a.x), half = acos(min(1.0, sqrt((double)d2) / (2 * r)));
            double lo = fmod(mid - half - eps + 2 * TAU, TAU), hi = fmod(mid + half + eps + 2 * TAU, TAU);
            ev.push_back({lo, -1}), ev.push_back({hi, 1});      // -1 sorts first: enter before leave
            if (lo > hi) ++inside;                              // already covered at angle 0
        }
        sort(ev.begin(), ev.end());
        best = max(best, inside);
        for (auto [angle, kind] : ev) best = max(best, inside -= kind);
    }
    return best;
}
// [endregion]
int main() {
    int r;
    cin >> r;
    cout << maxCovered(readPoints(), r) << "\n";
}
