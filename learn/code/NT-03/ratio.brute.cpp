#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
ll egcd(ll a, ll b, ll& x, ll& y) { if (!b) { x = 1; y = 0; return a; } ll x1, y1, g = egcd(b, a % b, x1, y1); x = y1; y = x1 - (a / b) * y1; return g; }
int main() {
    ll p, r, b, k;
    scanf("%lld %lld %lld %lld", &p, &r, &b, &k);
    ll T = r + b;
    ll num = 1, den = 1;                                   // exact (T <= 20, k <= 10)
    for (ll i = 0; i < k; ++i) { num *= max(0LL, r - i); den *= T - i; }
    ll g = __gcd(num, den);
    if (num == 0) { puts("0"); return 0; }
    num /= g; den /= g;
    ll x, y;
    egcd(den % p, p, x, y);
    x %= p; if (x < 0) x += p;
    printf("%lld\n", num % p * x % p);
}
