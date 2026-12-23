// Power sums modulo 10^9+7, contest version: the two inverses are constants.
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

int main() {
    int q;
    scanf("%d", &q);
    while (q--) {
        int k;
        ll n;
        scanf("%d %lld", &k, &n);
        // [region snippet]
        const ll MOD = 1000000007, INV2 = 500000004, INV6 = 166666668;   // 2 * INV2 = 1 and 6 * INV6 = 1 (mod MOD)
        ll a = n % MOD, b = (n + 1) % MOD, c = (2 * n + 1) % MOD, ans;
        if (k == 1) ans = a * b % MOD * INV2 % MOD;
        else if (k == 2) ans = a * b % MOD * c % MOD * INV6 % MOD;
        else { ll t = a * b % MOD * INV2 % MOD; ans = t * t % MOD; }
        // [endregion]
        printf("%lld\n", ans);
    }
}
