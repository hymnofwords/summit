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
    sort(p.begin(), p.end());
    p.erase(unique(p.begin(), p.end()), p.end());
    n = p.size();
    auto right = [&](P a, P b, P c) { __int128 v = (__int128)(b.x - a.x) * (c.y - a.y) - (__int128)(b.y - a.y) * (c.x - a.x); return v; };
    vector<int> nxt(n, -1);
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < n; ++j) {
            if (i == j) continue;
            bool ok = true;
            for (int k = 0; k < n && ok; ++k) {
                if (k == i || k == j) continue;
                __int128 v = right(p[i], p[j], p[k]);
                if (v < 0) ok = false;
                if (v == 0) {
                    bool inside = min(p[i], p[j]) < p[k] && p[k] < max(p[i], p[j]);
                    if (!inside) ok = false;
                }
            }
            if (ok) nxt[i] = j;
        }
    vector<P> h;
    if (n < 3) h = p;
    else {
        int i = 0;
        do { h.push_back(p[i]); i = nxt[i]; } while (i != 0 && (int)h.size() <= n);
    }
    cout << h.size() << "\n";
    for (auto& a : h) cout << a.x << " " << a.y << "\n";
}
