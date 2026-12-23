// Prints the traces for CMB-01.03. The input names the part:
//   pairs    ordered and unordered pairs from a, b, c, d
//   pascal   rows 0..10 of Pascal's triangle
//   sizes    which binomials fit in a long long, and where each way of computing them breaks
//   bounds   C(n, k) between (n/k)^k and (e n/k)^k
//   order    the multiplicative loop with "divide first" against "multiply first"
#include <cmath>
#include <cstdio>
#include <iostream>
#include <string>
#include <vector>

using u128 = unsigned __int128;
const u128 LL_MAX = (u128)9223372036854775807ULL;

std::string str(u128 x) { std::string s; do { s.insert(s.begin(), char('0' + int(x % 10))); x /= 10; } while (x); return s; }

u128 exactBinom(int n, int k) {              // in 128 bits, by the multiplicative method
    if (k < 0 || k > n) return 0;
    if (k > n - k) k = n - k;
    u128 r = 1;
    for (int i = 1; i <= k; i++) r = r * (n - k + i) / i;
    return r;
}

int main() {
    std::string part;
    std::cin >> part;
    if (part == "pairs") {
        std::string L = "abcd";
        std::string ordered, unordered;
        int no = 0, nu = 0;
        for (char x : L) for (char y : L) if (x != y) {
            ordered += (ordered.empty() ? "" : ", ") + std::string{x, y}; no++;
            if (x < y) { unordered += (unordered.empty() ? "" : ", ") + std::string("{") + x + ", " + y + "}"; nu++; }
        }
        std::printf("| Kind | List | How many |\n|---|---|---:|\n| Ordered pairs (first, second) | %s | %d |\n| Sets of two | %s | %d |\n", ordered.c_str(), no, unordered.c_str(), nu);
        std::printf("\n%d / 2! = %d.\n", no, no / 2);
    } else if (part == "pascal") {
        std::printf("| n | C(n, 0), C(n, 1), ..., C(n, n) | Row sum |\n|---:|---|---:|\n");
        for (int n = 0; n <= 10; n++) {
            std::string row; long long sum = 0;
            for (int k = 0; k <= n; k++) { row += (k ? " " : "") + str(exactBinom(n, k)); sum += (long long)exactBinom(n, k); }
            std::printf("| %d | %s | %lld |\n", n, row.c_str(), sum);
        }
    } else if (part == "sizes") {
        int lastRow = -1;
        for (int n = 0; n <= 70; n++) if (exactBinom(n, n / 2) <= LL_MAX) lastRow = n;
        std::printf("| Question | Answer |\n|---|---|\n");
        std::printf("| Largest n with every C(n, k) in a long long | %d (C(%d, %d) = %s) |\n", lastRow, lastRow, lastRow / 2, str(exactBinom(lastRow, lastRow / 2)).c_str());
        std::printf("| C(%d, %d) | %s, too big |\n", lastRow + 1, (lastRow + 1) / 2, str(exactBinom(lastRow + 1, (lastRow + 1) / 2)).c_str());
        std::printf("| Largest n for n! / (k! (n-k)!) with long long factorials | 20 (21! overflows) |\n");
        // multiplicative method: first n where some C(n, k) fits but an intermediate result * (n-k+i) does not
        int firstBad = -1, badK = -1;
        for (int n = 1; n <= 70 && firstBad < 0; n++)
            for (int k = 0; k <= n && firstBad < 0; k++) {
                if (exactBinom(n, k) > LL_MAX) continue;
                int kk = k > n - k ? n - k : k;
                u128 r = 1;
                for (int i = 1; i <= kk; i++) {
                    if (r * (n - kk + i) > LL_MAX) { firstBad = n; badK = k; break; }
                    r = r * (n - kk + i) / i;
                }
            }
        std::printf("| Smallest n where C(n, k) fits but the loop's product result * (n - k + i) does not | n = %d, k = %d (C = %s) |\n", firstBad, badK, str(exactBinom(firstBad, badK)).c_str());
    } else if (part == "bounds") {
        std::printf("| n | k | (n/k)^k | C(n, k) | (e n/k)^k |\n|---:|---:|---:|---:|---:|\n");
        for (auto [n, k] : std::vector<std::pair<int, int>>{{10, 3}, {20, 10}, {50, 5}, {60, 30}, {100, 3}}) {
            double lo = std::pow((double)n / k, k), hi = std::pow(std::exp(1.0) * n / k, k);
            std::printf("| %d | %d | %.3g | %s | %.3g |\n", n, k, lo, str(exactBinom(n, k)).c_str(), hi);
        }
    } else if (part == "order") {
        int shown = 0;
        std::printf("| n | k | Multiply first | Divide first | Exact |\n|---:|---:|---:|---:|---:|\n");
        for (int n = 1; n <= 8 && shown < 4; n++) for (int k = 0; k <= n && shown < 4; k++) {
            long long a = 1, b = 1;
            int kk = k > n - k ? n - k : k;          // both loops use the smaller of k and n - k
            for (int i = 1; i <= kk; i++) { a = a * (n - kk + i) / i; b = b / i * (n - kk + i); }
            if (b != a) { std::printf("| %d | %d | %lld | %lld | %s |\n", n, k, a, b, str(exactBinom(n, k)).c_str()); shown++; }
        }
    }
    return 0;
}
