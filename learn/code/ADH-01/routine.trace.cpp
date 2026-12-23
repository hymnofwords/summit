// Prints the traces for ADH-01.01. The input names the part:
//   pairs   every pair of the sample 3 8 5 2 7, its sum and whether it counts; brute and formula totals
//   sizes   how big the answer and the brute force get as n grows (all numbers the same parity)
#include <climits>
#include <cstdio>
#include <iostream>
#include <string>
#include <vector>

int main() {
    std::string part;
    std::cin >> part;
    if (part == "pairs") {
        std::vector<long long> a = {3, 8, 5, 2, 7};
        int n = (int)a.size();
        long long brute = 0, evens = 0, odds = 0;
        std::printf("| Pair (i, j) | Values | Sum | Even? |\n|---|---|---:|---|\n");
        for (int i = 0; i < n; i++)
            for (int j = i + 1; j < n; j++) {
                long long s = a[i] + a[j];
                if (s % 2 == 0) brute++;
                std::printf("| (%d, %d) | %lld + %lld | %lld | %s |\n", i + 1, j + 1, a[i], a[j], s, s % 2 == 0 ? "yes" : "no");
            }
        for (long long x : a) (x % 2 == 0 ? evens : odds)++;
        std::printf("\nBrute force: %lld pairs. Evens: %lld, odds: %lld, formula %lld*%lld/2 + %lld*%lld/2 = %lld.\n",
                    brute, evens, odds, evens, evens - 1, odds, odds - 1, evens * (evens - 1) / 2 + odds * (odds - 1) / 2);
    } else if (part == "sizes") {
        std::printf("| n | Pairs checked by the brute force = answer when all have the same parity | Fits in int? |\n|---:|---:|---|\n");
        for (long long n : {10LL, 1000LL, 50000LL, 65536LL, 65537LL, 200000LL}) {
            long long p = n * (n - 1) / 2;
            std::printf("| %lld | %lld | %s |\n", n, p, p <= INT_MAX ? "yes" : "no");
        }
        std::printf("\nINT_MAX = %d. At n = 200000 the answer is %.1f times INT_MAX.\n", INT_MAX, 199999.0 * 200000 / 2 / INT_MAX);
    }
    return 0;
}
