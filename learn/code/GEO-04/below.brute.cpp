#include <bits/stdc++.h>
using namespace std;
using ll = long long;
struct P { ll x, y; };
P operator-(P a, P b) { return {a.x - b.x, a.y - b.y}; }
ll cross(P a, P b) { return a.x * b.y - a.y * b.x; }
ll dot(P a, P b) { return a.x * b.x + a.y * b.y; }
bool operator<(P a, P b) { return a.x != b.x ? a.x < b.x : a.y < b.y; }
bool operator==(P a, P b) { return a.x == b.x && a.y == b.y; }
int main() {
    int n, m;
    cin >> n >> m;
    vector<array<ll, 4>> s(n);
    for (auto& [a, b, c, d] : s) cin >> a >> b >> c >> d;
    while (m--) {
        P q;
        cin >> q.x >> q.y;
        int best = -1;
        double bestY = -1e18;
        for (int i = 0; i < n; ++i) {
            auto [a, b, c, d] = s[i];
            if (q.x < a || q.x > c) continue;
            double y = b + double(d - b) * (q.x - a) / (c - a);
            if (y < q.y && y > bestY) bestY = y, best = i;
        }
        cout << best << " ";
    }
    cout << "\n";
}
