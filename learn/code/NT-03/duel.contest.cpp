// The duel, contest version: the answer collapses to a1*b2 / (a1*b2 + a2*b1 - a1*a2), one division of small integers.
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll MOD = 1000000007;

ll pw(ll b, ll e) { ll r = 1; for (b %= MOD; e; e >>= 1, b = b * b % MOD) if (e & 1) r = r * b % MOD; return r; }

int main() {
    int q;
    scanf("%d", &q);
    while (q--) {
        ll a1, b1, a2, b2;
        scanf("%lld %lld %lld %lld", &a1, &b1, &a2, &b2);
        // [region snippet]
        // p = a1/b1 and q = a2/b2: p / (1 - (1-p)(1-q)) multiplied top and bottom by b1*b2.
        ll top = a1 * b2, bottom = a1 * b2 + a2 * b1 - a1 * a2;   // bottom > 0 because a1 >= 1
        ll answer = top % MOD * pw(bottom, MOD - 2) % MOD;
        // [endregion]
        printf("%lld\n", answer);
    }
}
