#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
// extended Euclid: returns g and x, y with a x + b y = g
ll egcd(ll a, ll b, ll& x, ll& y) {
    if (!b) { x = 1; y = 0; return a; }
    ll x1, y1, g = egcd(b, a % b, x1, y1);
    x = y1; y = x1 - (a / b) * y1;
    return g;
}
int main() {
    ll p, n;
    scanf("%lld %lld", &p, &n);
    ll sum = 0;
    for (ll i = 1; i <= n; ++i) {
        ll x, y;
        egcd(i, p, x, y);
        x %= p; if (x < 0) x += p;
        sum = (sum + x) % p;
    }
    printf("%lld\n", sum);
}
