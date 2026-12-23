// geomod: r, n, m. Print (1 + r + r^2 + ... + r^(n-1)) mod m.
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef __int128 lll;
struct Pair { ll sum, power; };              // sum of the first k terms, and r^k, both modulo m
Pair go(ll r, ll k, ll m) {
    if (k == 0) return {0, 1 % m};
    if (k % 2 == 1) {
        Pair p = go(r, k - 1, m);
        return {(ll)((1 + (lll)r * p.sum) % m), (ll)((lll)p.power * r % m)};
    }
    Pair h = go(r, k / 2, m);
    return {(ll)((lll)h.sum * (1 + h.power) % m), (ll)((lll)h.power * h.power % m)};
}
int main() {
    ll r, n, m;
    scanf("%lld %lld %lld", &r, &n, &m);
    printf("%lld\n", go(r % m, n, m).sum % m);
}
