#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using u64 = unsigned long long;
using u128 = unsigned __int128;
// [region snippet]
// smallest positive solution of x^2 - D y^2 = 1, or {0, 0} if D is a square
pair<ll, ll> pell(ll D) {
    ll a0 = sqrtl((long double)D);
    if (a0 * a0 == D) return {0, 0};
    ll m = 0, d = 1, a = a0;
    __int128 h1 = 1, h = a0, k1 = 0, k = 1;              // two latest convergents h/k of sqrt(D)
    while (h * h - D * k * k != 1) {
        m = d * a - m;
        d = (D - m * m) / d;
        a = (a0 + m) / d;                                 // next term of the continued fraction
        tie(h1, h) = make_pair(h, a * h + h1);
        tie(k1, k) = make_pair(k, a * k + k1);
    }
    return {(ll)h, (ll)k};
}
// [endregion]
int main() {
    ll D;
    cin >> D;
    auto [x, y] = pell(D);
    cout << x << " " << y << "\n";
}
