// Abundant numbers, teaching version.
// Input: N (1 <= N <= 10^7). Output: how many n <= N have sigma(n) > 2n (the sum of all divisors exceeds 2n).
#include <iostream>
#include <vector>

// [region solve]
// sigma is multiplicative: for n = p^e * m with p not dividing m, sigma(n) = (1 + p + ... + p^e) * sigma(m).
long long countAbundant(int n) {
    std::vector<int> spf(n + 1, 0);
    for (int i = 2; i <= n; ++i)
        if (spf[i] == 0)
            for (int m = i; m <= n; m += i)
                if (spf[m] == 0) spf[m] = i;
    std::vector<long long> sigma(n + 1, 0);
    sigma[1] = 1;
    long long count = 0;
    for (int k = 2; k <= n; ++k) {
        int p = spf[k], rest = k, pk = 1;               // pk = the full power of p that divides k
        while (rest % p == 0) { rest /= p; pk *= p; }
        long long geometric = ((long long)pk * p - 1) / (p - 1);   // 1 + p + ... + p^e
        sigma[k] = geometric * sigma[rest];
        if (sigma[k] > 2LL * k) ++count;
    }
    return count;
}
// [endregion]

int main() {
    int n;
    std::cin >> n;
    std::cout << countAbundant(n) << "\n";
}
