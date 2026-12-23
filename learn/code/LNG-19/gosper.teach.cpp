// gosper: n bits (1 <= n <= 20) and k (0 <= k <= n). Look at all n-bit masks with exactly k bits set.
// Print how many there are, their sum, and the largest one.
#include <bits/stdc++.h>
using namespace std;

// [region solve]
struct Stats {
    long long count = 0, sum = 0;
    unsigned largest = 0;
};

unsigned nextSameBits(unsigned m) {                    // the next larger mask with the same popcount (Gosper's hack)
    unsigned lowest = m & (~m + 1);                    // the lowest set bit
    unsigned ripple = m + lowest;                      // it carries through the lowest block of ones
    unsigned ones = ((m ^ ripple) >> 2) / lowest;      // the ones that dropped out are brought back at the bottom
    return ripple | ones;
}

Stats walk(int n, int k) {
    Stats s;
    unsigned limit = 1u << n;
    unsigned m = k == 0 ? 0u : (1u << k) - 1;          // the smallest mask with k ones
    while (m < limit) {
        ++s.count, s.sum += m, s.largest = m;
        if (m == 0) break;                             // k = 0: the only mask is 0, and Gosper's step is undefined for it
        m = nextSameBits(m);
    }
    return s;
}
// [endregion]

int main() {
    int n, k;
    scanf("%d %d", &n, &k);
    Stats s = walk(n, k);
    printf("%lld %lld %u\n", s.count, s.sum, s.largest);
}
