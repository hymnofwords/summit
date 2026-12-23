// Prints the traces for CMB-01.06. The input names the part:
//   expand      (x + y)^3 written out as 8 words, grouped by the number of x's
//   rows        several row identities checked for n = 0..10
//   toggle      subsets of {a, b, c} paired by "add or remove a": even sizes against odd sizes
//   hockey      C(2,2) + C(3,2) + ... + C(6,2) and the 3-subsets of {1..7} by their largest element
//   vandermonde committees of 3 from 4 red and 3 blue players, by the number of red ones
//   partial     partial row sums of row 10: no simple pattern
//   exponent    n 2^(n-1) mod p for n = 10^9 + 8, with the exponent kept whole and wrongly reduced mod p
#include <cstdio>
#include <iostream>
#include <string>
#include <vector>

long long C(int n, int k) {
    if (k < 0 || k > n) return 0;
    long long r = 1;
    if (k > n - k) k = n - k;
    for (int i = 1; i <= k; i++) r = r * (n - k + i) / i;
    return r;
}
long long ipow(long long b, int e) { long long r = 1; while (e-- > 0) r *= b; return r; }

int main() {
    std::string part;
    std::cin >> part;
    if (part == "expand") {
        std::vector<std::string> byCount(4);
        for (int mask = 0; mask < 8; mask++) {
            std::string w; int xs = 0;
            for (int f = 2; f >= 0; f--) { bool x = (mask >> f) & 1; w += x ? 'x' : 'y'; xs += x; }
            byCount[xs] += (byCount[xs].empty() ? "" : ", ") + w;
        }
        std::printf("| Number of x's | Words (one letter from each bracket) | How many |\n|---:|---|---:|\n");
        for (int k = 3; k >= 0; k--) std::printf("| %d | %s | %lld |\n", k, byCount[k].c_str(), C(3, k));
        std::printf("\n(x + y)^3 = x^3 + 3x^2y + 3xy^2 + y^3.\n");
    } else if (part == "rows") {
        std::printf("| n | sum C(n,k) | 2^n | alternating sum | sum k C(n,k) | n 2^(n-1) | sum C(n,k)^2 | C(2n,n) | sum C(n,k) 2^k | 3^n |\n|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|\n");
        for (int n = 0; n <= 10; n++) {
            long long s = 0, alt = 0, sk = 0, sq = 0, s2 = 0;
            for (int k = 0; k <= n; k++) {
                s += C(n, k); alt += (k % 2 ? -1 : 1) * C(n, k); sk += k * C(n, k); sq += C(n, k) * C(n, k); s2 += C(n, k) * ipow(2, k);
            }
            std::string half = n == 0 ? "0" : std::to_string(n * ipow(2, n - 1));
            std::printf("| %d | %lld | %lld | %lld | %lld | %s | %lld | %lld | %lld | %lld |\n", n, s, ipow(2, n), alt, sk, half.c_str(), sq, C(2 * n, n), s2, ipow(3, n));
        }
    } else if (part == "toggle") {
        std::string names = "abc";
        std::printf("| Even size | Odd size (add or remove a) |\n|---|---|\n");
        for (int mask = 0; mask < 8; mask++) {
            if (__builtin_popcount(mask) % 2) continue;
            auto show = [&](int m) { std::string s = "{"; bool first = true; for (int i = 0; i < 3; i++) if (m >> i & 1) { s += (first ? "" : ", ") + std::string(1, names[i]); first = false; } return s + "}"; };
            std::printf("| %s | %s |\n", show(mask).c_str(), show(mask ^ 1).c_str());
        }
    } else if (part == "hockey") {
        int k = 2, n = 6;
        std::printf("| Largest element of the 3-subset of {1..7} | The other two come from | Count |\n|---:|---|---:|\n");
        long long total = 0;
        for (int m = k; m <= n; m++) {
            std::printf("| %d | {1..%d}: C(%d, 2) | %lld |\n", m + 1, m, m, C(m, k));
            total += C(m, k);
        }
        std::printf("\nTotal %lld = C(7, 3) = %lld.\n", total, C(n + 1, k + 1));
    } else if (part == "vandermonde") {
        std::printf("| Red players | Blue players | Ways |\n|---:|---:|---|\n");
        long long total = 0;
        for (int r = 0; r <= 3; r++) {
            std::printf("| %d | %d | C(4, %d) x C(3, %d) = %lld x %lld = %lld |\n", r, 3 - r, r, 3 - r, C(4, r), C(3, 3 - r), C(4, r) * C(3, 3 - r));
            total += C(4, r) * C(3, 3 - r);
        }
        std::printf("\nTotal %lld = C(7, 3) = %lld.\n", total, C(7, 3));
    } else if (part == "partial") {
        std::printf("| m | C(10, m) | C(10, 0) + ... + C(10, m) |\n|---:|---:|---:|\n");
        long long s = 0;
        for (int m = 0; m <= 10; m++) { s += C(10, m); std::printf("| %d | %lld | %lld |\n", m, C(10, m), s); }
    } else if (part == "exponent") {
        const long long MOD = 1000000007;
        auto pw = [&](long long b, long long e) { long long r = 1; b %= MOD; while (e > 0) { if (e & 1) r = r * b % MOD; b = b * b % MOD; e >>= 1; } return r; };
        long long n = 1000000008;
        long long nm = n % MOD;
        std::printf("| Computation | Result |\n|---|---:|\n");
        std::printf("| n mod p | %lld |\n", nm);
        std::printf("| n mod p x 2^(n - 1) mod p, exponent kept whole | %lld |\n", nm * pw(2, n - 1) % MOD);
        std::printf("| n mod p x 2^((n mod p) - 1) mod p, exponent reduced mod p | %lld |\n", nm * pw(2, nm - 1) % MOD);
        std::printf("| n mod p x 2^((n - 1) mod (p - 1)) mod p, exponent reduced mod p - 1 | %lld |\n", nm * pw(2, (n - 1) % (MOD - 1)) % MOD);
    }
    return 0;
}
