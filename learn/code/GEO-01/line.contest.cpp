#include <bits/stdc++.h>
using namespace std;
// [region snippet]
using ll = long long;
// the line a*x + b*y + c = 0 through two different points, in one standard form
array<ll, 3> lineThrough(ll x1, ll y1, ll x2, ll y2) {
    ll a = y1 - y2, b = x2 - x1, c = -(a * x1 + b * y1);
    ll g = gcd(gcd(a, b), c);
    a /= g, b /= g, c /= g;
    if (a < 0 || (a == 0 && b < 0)) a = -a, b = -b, c = -c;
    return {a, b, c};
}
// [endregion]
int main() {
    ll x1, y1, x2, y2;
    cin >> x1 >> y1 >> x2 >> y2;
    auto [a, b, c] = lineThrough(x1, y1, x2, y2);
    cout << a << " " << b << " " << c << "\n";
}
