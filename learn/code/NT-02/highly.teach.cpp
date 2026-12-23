// The number with the most divisors up to N, teaching version.
// Input: Q, then Q numbers N (1 <= N <= 10^15). Output per N: "n d", the smallest n <= N with the largest divisor count d.
#include <iostream>
#include <vector>

// [region solve]
// Divisors of p1^e1 * p2^e2 * ... number (e1 + 1)(e2 + 1)...; to get many of them the exponents never grow along the primes.
const int PRIMES[] = {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37, 41, 43, 47};

void search(int idx, long long n, int maxExp, long long divisors, long long limit, long long& bestN, long long& bestD) {
    if (divisors > bestD || (divisors == bestD && n < bestN)) { bestD = divisors; bestN = n; }
    if (idx == 15) return;
    long long p = PRIMES[idx], value = n;
    for (int e = 1; e <= maxExp; ++e) {
        if (value > limit / p) break;                   // value * p would pass the limit
        value *= p;
        search(idx + 1, value, e, divisors * (e + 1), limit, bestN, bestD);
    }
}
// [endregion]

int main() {
    int q;
    std::cin >> q;
    while (q--) {
        long long limit, bestN = 1, bestD = 1;
        std::cin >> limit;
        search(0, 1, 60, 1, limit, bestN, bestD);
        std::cout << bestN << " " << bestD << "\n";
    }
}
