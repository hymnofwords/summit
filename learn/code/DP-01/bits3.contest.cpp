// Binary strings with no three equal bits in a row, contest version.
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    scanf("%d", &n);
    const long long MOD = 1000000007;
    // [region snippet]
    long long one = 2, two = 0;                             // by symmetry, count the strings ending in a run of 1 and of 2 (both bits together)
    for (int length = 2; length <= n; ++length) {
        long long nextOne = (one + two) % MOD;              // switching bit starts a run of 1
        long long nextTwo = one;                            // repeating the bit grows a run of 1 to 2
        one = nextOne;
        two = nextTwo;
    }
    // [endregion]
    printf("%lld\n", (one + two) % MOD);
}
