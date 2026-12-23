#include <bits/stdc++.h>
using namespace std;
using ll = long long;
// [region snippet]
// sort directions by angle from the positive x axis, using integers only
int half(ll x, ll y) { return y > 0 || (y == 0 && x > 0) ? 0 : 1; }          // 0 for angles in [0, 180)
bool angleLess(pair<ll, ll> a, pair<ll, ll> b) {
    int ha = half(a.first, a.second), hb = half(b.first, b.second);
    if (ha != hb) return ha < hb;
    __int128 turn = (__int128)a.first * b.second - (__int128)a.second * b.first;
    if (turn != 0) return turn > 0;                                          // b is counter-clockwise of a
    return llabs(a.first) + llabs(a.second) < llabs(b.first) + llabs(b.second);   // same ray: shorter first
}
// [endregion]
int main() {
    int n;
    cin >> n;
    vector<pair<ll, ll>> p(n);
    for (auto& [x, y] : p) cin >> x >> y;
    sort(p.begin(), p.end(), angleLess);
    for (auto& [x, y] : p) cout << x << " " << y << "\n";
}
