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
// the k-th solution (k >= 1) modulo M: (x1 + y1 sqrt(D))^k
pair<ll, ll> kthSolution(ll D, ll k, ll M) {
    auto [x, y] = pell(D);
    ll rx = 1, ry = 0, bx = x % M, by = y % M;
    auto mul = [&](ll& a, ll& b, ll c, ll e) {          // (a + b r)(c + e r) with r^2 = D
        ll na = (a * c + D % M * b % M * e) % M;
        ll nb = (a * e + b * c) % M;
        a = na, b = nb;
    };
    for (; k; k >>= 1) {
        if (k & 1) mul(rx, ry, bx, by);
        mul(bx, by, bx, by);
    }
    return {rx, ry};
}
// [endregion]
int main() {
    ll D, k, M;
    cin >> D >> k >> M;
    auto [x, y] = kthSolution(D, k, M);
    cout << x << " " << y << "\n";
}
