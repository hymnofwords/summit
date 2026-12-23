// All red, contest version: stop as soon as the answer is certainly zero, divide with an inverse found by Fermat.
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

ll pw(ll b, ll e, ll p) { ll r = 1 % p; b %= p; for (; e; e >>= 1, b = b * b % p) if (e & 1) r = r * b % p; return r; }

int main() {
    ll p, r, b, k;
    scanf("%lld %lld %lld %lld", &p, &r, &b, &k);
    // [region snippet]
    if (k > r) { puts("0"); return 0; }                    // more draws than red balls: impossible
    ll top = 1 % p, bottom = 1 % p;
    for (ll i = 0; i < k; ++i) {
        top = top * ((r - i) % p) % p;
        bottom = bottom * ((r + b - i) % p) % p;
    }
    printf("%lld\n", top * pw(bottom, p - 2, p) % p);
    // [endregion]
}
