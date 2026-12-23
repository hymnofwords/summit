// Painting a fence, contest version.
#include <bits/stdc++.h>
using namespace std;

int main() {
    long long n, k;
    scanf("%lld %lld", &n, &k);
    const long long MOD = 1000000007;
    if (n == 1) { printf("%lld\n", k % MOD); return 0; }
    // [region snippet]
    long long same = k % MOD, diff = k * (k - 1) % MOD;
    for (long long post = 3; post <= n; ++post) {
        long long nextSame = diff;
        long long nextDiff = (same + diff) % MOD * ((k - 1) % MOD) % MOD;
        same = nextSame;
        diff = nextDiff;
    }
    // [endregion]
    printf("%lld\n", (same + diff) % MOD);
}
