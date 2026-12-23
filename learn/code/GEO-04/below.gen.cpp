#include <bits/stdc++.h>
using namespace std;
using ll = long long;
struct P { ll x, y; };
P operator-(P a, P b) { return {a.x - b.x, a.y - b.y}; }
ll cross(P a, P b) { return a.x * b.y - a.y * b.x; }
ll dot(P a, P b) { return a.x * b.x + a.y * b.y; }
bool operator<(P a, P b) { return a.x != b.x ? a.x < b.x : a.y < b.y; }
bool operator==(P a, P b) { return a.x == b.x && a.y == b.y; }
int side(P a, P b, P c) { ll v = cross(b - a, c - a); return (v > 0) - (v < 0); }
bool on(P a, P b, P c) { return side(a, b, c) == 0 && dot(c - a, c - b) <= 0; }
bool meets(P a, P b, P c, P d) {
    if (side(a, b, c) * side(a, b, d) < 0 && side(c, d, a) * side(c, d, b) < 0) return true;
    return on(a, b, c) || on(a, b, d) || on(c, d, a) || on(c, d, b);
}
int main(int, char** argv) {
    mt19937 rng(atoi(argv[1]));
    auto R = [&](int a, int b) { return a + (int)(rng() % (unsigned)(b - a + 1)); };
    vector<pair<P, P>> s;
    int want = R(1, 7), m = R(1, 8);
    for (int tries = 0; tries < 200 && (int)s.size() < want; ++tries) {
        P a{R(0, 12), R(0, 12)}, b{R(0, 12), R(0, 12)};
        if (a.x == b.x) continue;
        if (b.x < a.x) swap(a, b);
        bool ok = true;
        for (auto& [c, d] : s) ok &= !meets(a, b, c, d);
        if (ok) s.push_back({a, b});
    }
    vector<P> q;
    while ((int)q.size() < m) {
        P p{R(-1, 13), R(-1, 13)};
        bool ok = true;
        for (auto& [a, b] : s) ok &= !on(a, b, p);
        if (ok) q.push_back(p);
    }
    cout << s.size() << " " << m << "\n";
    for (auto& [a, b] : s) cout << a.x << " " << a.y << " " << b.x << " " << b.y << "\n";
    for (P p : q) cout << p.x << " " << p.y << "\n";
}
