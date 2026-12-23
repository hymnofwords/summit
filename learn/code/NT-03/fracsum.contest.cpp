// Sum of fractions modulo a prime, contest version: invert all denominators with ONE power (batch inversion).
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

ll pw(ll b, ll e, ll p) { ll r = 1 % p; b %= p; for (; e; e >>= 1, b = b * b % p) if (e & 1) r = r * b % p; return r; }

int main() {
    ll p;
    int n;
    scanf("%lld %d", &p, &n);
    vector<ll> a(n), b(n);
    for (int i = 0; i < n; ++i) scanf("%lld %lld", &a[i], &b[i]);
    // [region snippet]
    // prefix[i] = b_0 * b_1 * ... * b_{i-1}.  Invert the full product once, then peel one b off at a time:
    // inv(b_i) = prefix[i] * inv(prefix[i+1]), and inv(prefix[i]) = inv(prefix[i+1]) * b_i.
    vector<ll> prefix(n + 1, 1 % p);
    for (int i = 0; i < n; ++i) prefix[i + 1] = prefix[i] * (b[i] % p) % p;
    ll invAll = pw(prefix[n], p - 2, p), sum = 0;
    for (int i = n - 1; i >= 0; --i) {
        ll invB = invAll * prefix[i] % p;                  // = 1 / b_i
        sum = (sum + a[i] % p * invB) % p;
        invAll = invAll * (b[i] % p) % p;                  // now = 1 / (b_0 ... b_{i-1})
    }
    // [endregion]
    printf("%lld\n", sum);
}
