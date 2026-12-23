// Prints the traces for ADH-01.03. The input names the part:
//   table     squares in an n x n grid for n = 1..8, counted by brute force, with first and second differences
//   bysize    the n = 4 grid split by square size: how many squares of each size
//   mersenne  2^p - 1 for the primes p up to 13, and its smallest prime factor
//   digitsum  the total of the digit sums of 1..n, first for n = 9, 99, 999, 9999, then for a few other n
#include <cstdio>
#include <iostream>
#include <string>
#include <vector>

long long bruteSquares(int n) {
    long long count = 0;
    for (int k = 1; k <= n; k++)
        for (int r = 0; r + k <= n; r++)
            for (int c = 0; c + k <= n; c++) count++;
    return count;
}

int main() {
    std::string part;
    std::cin >> part;
    if (part == "table") {
        std::vector<long long> s(9, 0);
        for (int n = 1; n <= 8; n++) s[n] = bruteSquares(n);
        std::printf("| n | Squares | Difference from n - 1 | Second difference |\n|---:|---:|---:|---:|\n");
        for (int n = 1; n <= 8; n++) {
            std::string d1 = n >= 2 ? std::to_string(s[n] - s[n - 1]) : "";
            std::string d2 = n >= 3 ? std::to_string((s[n] - s[n - 1]) - (s[n - 1] - s[n - 2])) : "";
            std::printf("| %d | %lld | %s | %s |\n", n, s[n], d1.c_str(), d2.c_str());
        }
    } else if (part == "bysize") {
        int n = 4;
        long long total = 0;
        std::printf("| Size k | Positions across | Positions down | Squares of size k |\n|---:|---:|---:|---:|\n");
        for (int k = 1; k <= n; k++) {
            long long cnt = 0;
            for (int r = 0; r + k <= n; r++)
                for (int c = 0; c + k <= n; c++) cnt++;
            total += cnt;
            std::printf("| %d | %d | %d | %lld |\n", k, n - k + 1, n - k + 1, cnt);
        }
        std::printf("\nTotal for n = %d: %lld.\n", n, total);
    } else if (part == "digitsum") {
        auto digitSum = [](long long x) { long long s = 0; for (; x > 0; x /= 10) s += x % 10; return s; };
        std::printf("| n | Total of digit sums of 1..n |\n|---:|---:|\n");
        for (long long n : {9LL, 99LL, 999LL, 9999LL, 99999LL, 12LL, 345LL, 2026LL}) {
            long long total = 0;
            for (long long x = 1; x <= n; x++) total += digitSum(x);
            std::printf("| %lld | %lld |\n", n, total);
        }
    } else if (part == "mersenne") {
        std::printf("| p | 2^p - 1 | Smallest prime factor | Prime? |\n|---:|---:|---:|---|\n");
        for (long long p : {2LL, 3LL, 5LL, 7LL, 11LL, 13LL}) {
            long long m = (1LL << p) - 1, f = m;
            for (long long d = 2; d * d <= m; d++) if (m % d == 0) { f = d; break; }
            std::printf("| %lld | %lld | %lld | %s |\n", p, m, f, f == m ? "yes" : "no");
        }
    }
    return 0;
}
