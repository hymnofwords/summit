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
// Graham scan: sort by angle around the lowest point, then keep only left turns
vector<P> grahamHull(vector<P> p) {
    sort(p.begin(), p.end());
    p.erase(unique(p.begin(), p.end()), p.end());
    if (p.size() < 3) return p;
    P o = p[0];                                                  // leftmost, then lowest: all others are to the right
    auto d2 = [&](P a) { return (__int128)(a.x - o.x) * (a.x - o.x) + (__int128)(a.y - o.y) * (a.y - o.y); };
    sort(p.begin() + 1, p.end(), [&](P a, P b) {
        ll c = cross(o, a, b);
        return c ? c > 0 : d2(a) < d2(b);                        // nearer first on the same ray
    });
    vector<P> h;
    for (P a : p) {
        while (h.size() > 1 && cross(h[h.size() - 2], h.back(), a) <= 0) h.pop_back();
        h.push_back(a);
    }
    while (h.size() > 2 && cross(h[h.size() - 2], h.back(), o) == 0) h.pop_back();   // last ray back to o
    return h;
}
// [endregion]
int main() {
    int n;
    cin >> n;
    vector<P> p(n);
    for (auto& a : p) cin >> a.x >> a.y;
    auto h = grahamHull(p);
    cout << h.size() << "\n";
    for (auto& a : h) cout << a.x << " " << a.y << "\n";
}
