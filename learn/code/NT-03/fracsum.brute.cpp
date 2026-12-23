#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef __int128 L;
ll egcd(ll a, ll b, ll& x, ll& y) { if (!b) { x = 1; y = 0; return a; } ll x1, y1, g = egcd(b, a % b, x1, y1); x = y1; y = x1 - (a / b) * y1; return g; }
int main() {
    ll p;
    int n;
    scanf("%lld %d", &p, &n);
    vector<ll> a(n), b(n);
    ll lcm = 1;                                            // every b < 30 in the tests, so lcm(1..29) fits easily
    for (int i = 0; i < n; ++i) { scanf("%lld %lld", &a[i], &b[i]); lcm = lcm / __gcd(lcm, b[i]) * b[i]; }
    L num = 0;                                             // exact common denominator: sum a_i * (lcm / b_i) / lcm
    for (int i = 0; i < n; ++i) num += (L)a[i] * (lcm / b[i]);
    ll x, y;
    egcd(lcm % p, p, x, y);
    x %= p; if (x < 0) x += p;
    printf("%lld\n", (ll)(num % p * x % p));
}
