// Tilings of a 2 x n corridor, contest version.
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    scanf("%d", &n);
    const long long MOD = 1000000007;
    // [region snippet]
    long long two = 1, one = 1;                             // ways for lengths i - 2 and i - 1
    for (int i = 2; i <= n; ++i) {
        long long now = (one + 2 * two) % MOD;
        two = one;
        one = now;
    }
    // [endregion]
    printf("%lld\n", one);
}
