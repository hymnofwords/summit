#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using u64 = unsigned long long;
using u128 = unsigned __int128;
// [region snippet]
// the fraction with the smallest denominator strictly between a/b and c/d, 0 <= a/b < c/d
pair<ll, ll> simplest(ll a, ll b, ll c, ll d) {             // d may be 0, meaning infinity
    ll n = a / b;
    if ((n + 1) * d < c) return {n + 1, 1};                 // an integer fits
    a -= n * b, c -= n * d;                                 // otherwise both share the integer part n
    if (a == 0) {
        ll k = d / c + 1;                                   // smallest 1/k below c/d
        return {n * k + 1, k};
    }
    auto [p, q] = simplest(d, c, b, a);                     // reciprocals reverse the interval
    return {n * p + q, p};
}
// [endregion]
int main() {
    ll a, b, c, d;
    cin >> a >> b >> c >> d;
    auto [p, q] = simplest(a, b, c, d);
    cout << p << " " << q << "\n";
}
