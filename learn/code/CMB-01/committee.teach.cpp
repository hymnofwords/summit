// Example problem E1 of CMB-01.03 "Committee with a rule", teaching version.
// Input: t, then t lines "s j k": s seniors, j juniors (s + j <= 60), committee size k (1 <= k <= 60).
// The committee must have at least one senior and at least one junior. Print the number of committees.
#include <algorithm>
#include <iostream>

// [region binom]
// C(n, k): the number of k-element subsets of an n-element set. Exact for n <= 61 (see the sizes table).
long long binom(long long n, long long k) {
    if (k < 0 || k > n) return 0;            // no such subsets
    k = std::min(k, n - k);                   // symmetry: C(n, k) = C(n, n - k), fewer steps
    long long result = 1;                     // after step i, result = C(n - k + i, i)
    for (long long i = 1; i <= k; i++) {
        result = result * (n - k + i) / i;    // multiply first, then divide: the division is exact
    }
    return result;
}
// [endregion]

// [region committee]
long long committees(long long s, long long j, long long k) {
    long long all = binom(s + j, k);         // every committee of k people
    long long onlySeniors = binom(s, k);     // no junior in it
    long long onlyJuniors = binom(j, k);     // no senior in it
    return all - onlySeniors - onlyJuniors;  // the two bad groups never overlap, since k >= 1
}
// [endregion]

int main() {
    int t;
    std::cin >> t;
    while (t--) {
        long long s, j, k;
        std::cin >> s >> j >> k;
        std::cout << committees(s, j, k) << '\n';
    }
    return 0;
}
