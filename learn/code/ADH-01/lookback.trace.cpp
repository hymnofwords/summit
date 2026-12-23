// Prints the traces for ADH-01.06. The input names the part:
//   checks  the squares formula n(n+1)(2n+1)/6 checked against small cases, against the size n^3/3,
//           and against a second derivation (adding (n-k+1)^2 over the sizes k)
//   rect    rectangles in an n x n grid for n = 1..6: brute force against (n(n+1)/2)^2
#include <cstdio>
#include <iostream>
#include <string>

long long formula(long long n) { return n * (n + 1) * (2 * n + 1) / 6; }

int main() {
    std::string part;
    std::cin >> part;
    if (part == "checks") {
        std::printf("| n | Formula | Brute force | Adding (n-k+1)^2 over k | n^3/3 | Formula / (n^3/3) |\n|---:|---:|---:|---:|---:|---:|\n");
        for (long long n : {1LL, 2LL, 3LL, 10LL, 100LL, 1000LL}) {
            long long brute = 0, bySize = 0;
            for (long long k = 1; k <= n; k++) {
                bySize += (n - k + 1) * (n - k + 1);
                if (n <= 100)
                    for (long long r = 0; r + k <= n; r++)
                        for (long long c = 0; c + k <= n; c++) brute++;
            }
            double cube = (double)n * n * n / 3;
            std::string b = n <= 100 ? std::to_string(brute) : "(skipped)";
            std::printf("| %lld | %lld | %s | %lld | %.1f | %.4f |\n", n, formula(n), b.c_str(), bySize, cube, formula(n) / cube);
        }
    } else if (part == "rect") {
        std::printf("| n | Rectangles (brute force) | (n(n+1)/2)^2 | Squares among them |\n|---:|---:|---:|---:|\n");
        for (long long n = 1; n <= 6; n++) {
            long long brute = 0;
            for (long long r = 0; r < n; r++)
                for (long long c = 0; c < n; c++)
                    for (long long h = 1; r + h <= n; h++)
                        for (long long w = 1; c + w <= n; w++) brute++;
            long long p = n * (n + 1) / 2;
            std::printf("| %lld | %lld | %lld | %lld |\n", n, brute, p * p, formula(n));
        }
    }
    return 0;
}
