// Sum of pairwise products modulo 10^9+7, contest version: ((sum)^2 - (sum of squares)) / 2.
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    scanf("%d", &n);
    // [region snippet]
    const long long MOD = 1000000007, INV2 = 500000004;     // 2 * 500000004 = 1000000008 = 1 (mod MOD)
    long long sum = 0, squares = 0;
    for (int i = 0; i < n; ++i) {
        long long x;
        scanf("%lld", &x);
        x %= MOD;
        sum = (sum + x) % MOD;
        squares = (squares + x * x) % MOD;
    }
    long long answer = ((sum * sum - squares) % MOD + MOD) % MOD * INV2 % MOD;
    // [endregion]
    printf("%lld\n", answer);
}
