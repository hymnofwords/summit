#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
ll egcd(ll a, ll b, ll& x, ll& y) { if (!b) { x = 1; y = 0; return a; } ll x1, y1, g = egcd(b, a % b, x1, y1); x = y1; y = x1 - (a / b) * y1; return g; }
int main() {
    int q;
    scanf("%d", &q);
    const ll MOD = 1000000007;
    while (q--) {
        ll a1, b1, a2, b2;
        scanf("%lld %lld %lld %lld", &a1, &b1, &a2, &b2);
        // exact fractions: P(A) = a1/b1, miss1 = (b1-a1)/b1, etc.; solve  W = P(A) + miss1 * miss2 * W  as W = N / D.
        ll N = a1 * b2, D = b1 * b2 - (b1 - a1) * (b2 - a2);   // W * D = N after multiplying through by b1*b2
        ll g = __gcd(N, D);
        N /= g; D /= g;
        ll x, y;
        egcd(D % MOD, MOD, x, y);
        x %= MOD; if (x < 0) x += MOD;
        printf("%lld\n", N % MOD * x % MOD);
    }
}
