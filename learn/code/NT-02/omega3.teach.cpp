// Numbers with exactly three different prime factors, teaching version.
// Input: N (2 <= N <= 10^7). Output: how many k in [2, N] have exactly three distinct prime divisors.
#include <iostream>
#include <vector>

// [region solve]
// With the smallest-prime-factor table, omega[k] (the number of distinct primes of k) follows from omega[k / p].
long long countThreePrimes(int n) {
    std::vector<int> spf(n + 1, 0), omega(n + 1, 0);
    for (int i = 2; i <= n; ++i)
        if (spf[i] == 0)
            for (int m = i; m <= n; m += i)
                if (spf[m] == 0) spf[m] = i;
    long long count = 0;
    for (int k = 2; k <= n; ++k) {
        int p = spf[k], rest = k / p;
        omega[k] = omega[rest] + (rest % p == 0 ? 0 : 1);   // the prime p is new unless it also divides k / p
        if (omega[k] == 3) ++count;
    }
    return count;
}
// [endregion]

int main() {
    int n;
    std::cin >> n;
    std::cout << countThreePrimes(n) << "\n";
}
