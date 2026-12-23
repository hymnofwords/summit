// Odd xor pairs, contest version: one pass, count earlier numbers of each parity.
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    scanf("%d", &n);
    // [region snippet]
    long long seen[2] = {0, 0}, pairs = 0;
    for (int i = 0; i < n; ++i) {
        unsigned long long a;
        scanf("%llu", &a);
        int p = popcount(a) & 1;
        pairs += seen[p ^ 1];                      // earlier numbers of the other parity
        ++seen[p];
    }
    // [endregion]
    printf("%lld\n", pairs);
}
