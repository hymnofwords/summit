// Prints the traces for CMB-01.04. The input names the part:
//   divide    C(6, 3) mod 7 by dividing remainders, against the truth
//   inverses  every x from 1 to 6 with x^5 mod 7, its inverse by Fermat
//   modpow    the rounds of binary exponentiation for 7^22 mod 10^9 + 7
//   tables    fact and invFact modulo 7 for i = 0..6, and C(n, k) mod 7 from them
//   smallp    the tables modulo 13 used for n >= 13, against Pascal's triangle modulo 13
//   overflow  multiplying remainders of 10^9 + 7 in 32 bits, and three at once in 64 bits
//   negative  a difference of remainders with % in C++
//   notprime  the "Fermat inverse" x^(m-2) when m is not prime
#include <cstdint>
#include <cstdio>
#include <iostream>
#include <string>
#include <vector>

long long pw(long long b, long long e, long long m) { long long r = 1 % m; b %= m; while (e) { if (e & 1) r = r * b % m; b = b * b % m; e >>= 1; } return r; }

int main() {
    std::string part;
    std::cin >> part;
    if (part == "divide") {
        long long p = 7, f6 = 720 % p, f3 = 6 % p;
        std::printf("| Quantity | Value | mod 7 |\n|---|---:|---:|\n| 6! | 720 | %lld |\n| 3! | 6 | %lld |\n| C(6, 3) = 720 / (6 x 6) | 20 | %lld |\n", f6, f3, 20 % p);
        std::printf("\nDividing the remainders: %lld / (%lld x %lld) = %lld / %lld, which is %lld in whole-number division and not %lld.\n", f6, f3, f3, f6, f3 * f3, f6 / (f3 * f3), 20 % p);
        long long inv6 = pw(6, p - 2, p);
        std::printf("Multiplying by the inverse instead: inverse of 6 mod 7 = %lld, and 6 x %lld x %lld mod 7 = %lld.\n", inv6, inv6, inv6, f6 * inv6 % p * inv6 % p);
    } else if (part == "inverses") {
        std::printf("| x | x^5 mod 7 | x * x^5 mod 7 |\n|---:|---:|---:|\n");
        for (int x = 1; x < 7; x++) { long long y = pw(x, 5, 7); std::printf("| %d | %lld | %lld |\n", x, y, x * y % 7); }
    } else if (part == "modpow") {
        const long long MOD = 1000000007;
        long long base = 7, e = 22, r = 1;
        std::printf("| Round | Lowest bit of exp | exp | result before | base (7^(2^round)) | result after |\n|---:|---:|---:|---:|---:|---:|\n");
        int round = 0;
        while (e > 0) {
            long long before = r;
            if (e & 1) r = r * base % MOD;
            std::printf("| %d | %lld | %lld | %lld | %lld | %lld |\n", round, e & 1, e, before, base, r);
            base = base * base % MOD; e >>= 1; round++;
        }
        long long slow = 1;
        for (int i = 0; i < 22; i++) slow = slow * 7 % MOD;
        std::printf("\nBinary exponentiation: %lld. Multiplying 22 times: %lld.\n", r, slow);
    } else if (part == "tables") {
        long long p = 7;
        std::vector<long long> f(7, 1), inv(7, 1);
        for (int i = 1; i < 7; i++) f[i] = f[i - 1] * i % p;
        inv[6] = pw(f[6], p - 2, p);
        for (int i = 6; i >= 1; i--) inv[i - 1] = inv[i] * i % p;
        std::printf("| i | i! | i! mod 7 | invFact[i] | i! x invFact[i] mod 7 |\n|---:|---:|---:|---:|---:|\n");
        long long real = 1;
        for (int i = 0; i < 7; i++) { if (i) real *= i; std::printf("| %d | %lld | %lld | %lld | %lld |\n", i, real, f[i], inv[i], f[i] * inv[i] % p); }
        std::printf("\nC(6, 3) mod 7 = fact[6] x invFact[3] x invFact[3] = %lld x %lld x %lld mod 7 = %lld (C(6, 3) = 20, and 20 mod 7 = 6).\n", f[6], inv[3], inv[3], f[6] * inv[3] % p * inv[3] % p);
    } else if (part == "smallp") {
        const long long p = 13;
        const int N = 16;
        std::vector<long long> f(N + 1, 1), inv(N + 1, 1);
        for (int i = 1; i <= N; i++) f[i] = f[i - 1] * i % p;
        inv[N] = pw(f[N], p - 2, p);
        for (int i = N; i >= 1; i--) inv[i - 1] = inv[i] * i % p;
        std::vector<std::vector<long long>> c(N + 1, std::vector<long long>(N + 1, 0));
        for (int n = 0; n <= N; n++) { c[n][0] = 1; for (int k = 1; k <= n; k++) c[n][k] = (c[n - 1][k - 1] + c[n - 1][k]) % p; }
        std::printf("| n | k | C(n, k) | true C(n, k) mod 13 | from the tables mod 13 |\n|---:|---:|---:|---:|---:|\n");
        long long exact[17][17] = {};
        for (int n = 0; n <= N; n++) { exact[n][0] = 1; for (int k = 1; k <= n; k++) exact[n][k] = exact[n - 1][k - 1] + exact[n - 1][k]; }
        for (auto [n, k] : std::vector<std::pair<int, int>>{{12, 5}, {13, 1}, {14, 1}, {14, 2}, {16, 8}}) {
            std::printf("| %d | %d | %lld | %lld | %lld |\n", n, k, exact[n][k], c[n][k], f[n] * inv[k] % p * inv[n - k] % p);
        }
        std::printf("\nfact[12] mod 13 = %lld, fact[13] mod 13 = %lld, invFact[16] = %lld.\n", f[12], f[13], inv[N]);
    } else if (part == "overflow") {
        const long long MOD = 1000000007;
        long long a = MOD - 1, b = MOD - 2, c = MOD - 3;
        uint32_t a32 = (uint32_t)a, b32 = (uint32_t)b;
        uint32_t wrapped32 = a32 * b32;                       // what a 32-bit multiplication keeps
        std::printf("a = %lld, b = %lld, c = %lld\n\n", a, b, c);
        std::printf("| Computation | Result |\n|---|---:|\n");
        std::printf("| a x b in 32 bits, then mod | %lld |\n", (long long)wrapped32 % MOD);
        std::printf("| a x b in 64 bits, then mod | %lld |\n", a * b % MOD);
        uint64_t wrapped64 = (uint64_t)a * (uint64_t)b * (uint64_t)c;   // 64-bit wrap-around
        std::printf("| a x b x c in 64 bits, then mod | %llu |\n", (unsigned long long)(wrapped64 % MOD));
        std::printf("| (a x b mod p) x c mod p | %lld |\n", a * b % MOD * c % MOD);
        std::printf("\na x b = %lld fits in 64 bits (limit 9223372036854775807); a x b x c is about 10^27.\n", a * b);
    } else if (part == "negative") {
        const long long p = 7;
        long long x = 3, y = 5;
        std::printf("| Expression | C++ result |\n|---|---:|\n| (3 - 5) %% 7 | %lld |\n| (3 - 5 + 7) %% 7 | %lld |\n| ((3 - 5) %% 7 + 7) %% 7 | %lld |\n", (x - y) % p, (x - y + p) % p, ((x - y) % p + p) % p);
    } else if (part == "notprime") {
        std::printf("| m | x | x^(m-2) mod m | x * x^(m-2) mod m | true inverse |\n|---:|---:|---:|---:|---|\n");
        for (auto [m, x] : std::vector<std::pair<long long, long long>>{{9, 2}, {10, 3}, {4, 2}, {7, 3}}) {
            long long y = pw(x, m - 2, m), real = -1;
            for (long long z = 1; z < m; z++) if (x * z % m == 1) real = z;
            std::printf("| %lld | %lld | %lld | %lld | %s |\n", m, x, y, x * y % m, real < 0 ? "none" : std::to_string(real).c_str());
        }
    }
    return 0;
}
