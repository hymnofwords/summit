#include <bits/stdc++.h>
using namespace std;
using ll = long long;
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
int main() {
    double r;
    cin >> r;
    auto p = readPoints();
    vector<pair<double, double>> c;
    for (P a : p) {
        c.push_back({a.x, a.y});
        for (P b : p) {
            double dx = b.x - a.x, dy = b.y - a.y, d = hypot(dx, dy);
            if (d == 0 || d > 2 * r + 1e-9) continue;
            double h = sqrt(max(0.0, r * r - d * d / 4));
            c.push_back({a.x + dx / 2 - dy / d * h, a.y + dy / 2 + dx / d * h});
        }
    }
    int best = 0;
    for (auto [x, y] : c) {
        int k = 0;
        for (P a : p) k += hypot(a.x - x, a.y - y) <= r + 1e-7;
        best = max(best, k);
    }
    cout << best << "\n";
}
