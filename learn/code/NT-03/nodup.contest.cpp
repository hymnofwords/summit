// Strings with no equal neighbours, contest version: recursive power.
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
const ll MOD = 1000000007;

// [region snippet]
ll pw(ll b, ull e) {
    if (e == 0) return 1;
    ll h = pw(b, e / 2);
    h = h * h % MOD;
    return e & 1 ? h * b % MOD : h;
}
// [endregion]

int main() {
    int q;
    scanf("%d", &q);
    while (q--) {
        ll k;
        ull n;
        scanf("%lld %llu", &k, &n);
        printf("%lld\n", k % MOD * pw((k - 1) % MOD, n - 1) % MOD);
    }
}
