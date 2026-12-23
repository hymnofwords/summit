#include <bits/stdc++.h>
using namespace std;
// [region snippet]
using ll = long long;
struct P { ll x, y; };
P operator-(P a, P b) { return {a.x - b.x, a.y - b.y}; }
ll cross(P a, P b) { return a.x * b.y - a.y * b.x; }
ll dot(P a, P b) { return a.x * b.x + a.y * b.y; }
// +1 if a -> b -> c turns left, -1 if right, 0 if the three are on one line
int orient(P a, P b, P c) {
    ll v = cross(b - a, c - a);
    return (v > 0) - (v < 0);
}
// [endregion]
int main() {
    P a, b, c;
    cin >> a.x >> a.y >> b.x >> b.y >> c.x >> c.y;
    cout << orient(a, b, c) << "\n";
}
