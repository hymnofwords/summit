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
// positive when d is inside the circle through a, b, c given counter-clockwise; exact
bool inCircle(P a, P b, P c, P d) {
    P u = a - d, v = b - d, w = c - d;
    return (__int128)dot(u, u) * cross(v, w) + (__int128)dot(v, v) * cross(w, u) + (__int128)dot(w, w) * cross(u, v) > 0;
}
// Delaunay triangles of points in general position: any triangulation, then flip bad edges
vector<array<int, 3>> delaunay(const vector<P>& p) {
    int n = p.size();
    vector<int> order(n), h;
    iota(order.begin(), order.end(), 0);
    sort(order.begin(), order.end(), [&](int i, int j) { return p[i] < p[j]; });
    vector<array<int, 3>> t;
    auto turn = [&](int a, int b, int c) { return cross(p[b] - p[a], p[c] - p[a]); };
    if (n < 3) return t;
    int a = order[0], b = order[1], c = order[2];
    if (turn(a, b, c) < 0) swap(b, c);
    t.push_back({a, b, c}), h = {a, b, c};
    for (int k = 3; k < n; ++k) {                          // the new point lies right of all others
        int v = order[k], m = h.size(), from = -1;
        auto visible = [&](int i) { return turn(h[i], h[(i + 1) % m], v) < 0; };
        for (int i = 0; i < m; ++i)
            if (visible(i) && !visible((i + m - 1) % m)) from = i;
        vector<int> next{v};
        int i = from;
        for (; visible(i); i = (i + 1) % m) t.push_back({h[(i + 1) % m], h[i], v});
        for (;; i = (i + 1) % m) {
            next.push_back(h[i]);
            if (i == from) break;
        }
        h = next;
    }
    for (bool changed = true; changed;) {                  // Lawson's flips
        changed = false;
        map<pair<int, int>, int> owner;                    // directed edge to triangle
        for (int i = 0; i < (int)t.size() && !changed; ++i)
            for (int e = 0; e < 3 && !changed; ++e) {
                int u = t[i][e], v = t[i][(e + 1) % 3], x = t[i][(e + 2) % 3];
                auto it = owner.find({v, u});
                if (it == owner.end()) { owner[{u, v}] = i; continue; }
                int j = it->second, y = t[j][0] + t[j][1] + t[j][2] - u - v;
                if (inCircle(p[u], p[v], p[x], p[y])) {
                    t[i] = {x, u, y}, t[j] = {y, v, x};    // replace edge uv by xy
                    changed = true;
                }
            }
    }
    return t;
}
// [endregion]
vector<P> readPoints() {
    int n;
    cin >> n;
    vector<P> p(n);
    for (P& q : p) cin >> q.x >> q.y;
    return p;
}
int main() {
    auto t = delaunay(readPoints());
    for (auto& a : t) sort(a.begin(), a.end());
    sort(t.begin(), t.end());
    cout << t.size() << "\n";
    for (auto [a, b, c] : t) cout << a << " " << b << " " << c << "\n";
}
