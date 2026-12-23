#pragma once
#include <cstdint>
#include <vector>

constexpr long long MOD = 1'000'000'007;

inline long long power(long long b, long long e, long long m = MOD) {
    long long r = 1 % m;
    for (b %= m; e > 0; e >>= 1, b = b * b % m)
        if (e & 1) r = r * b % m;
    return r;
}

// Factorials and inverse factorials up to n, for binomials modulo the prime MOD.
struct Binom {
    std::vector<long long> f, g;
    explicit Binom(int n) : f(n + 1, 1), g(n + 1, 1) {
        for (int i = 1; i <= n; ++i) f[i] = f[i - 1] * i % MOD;
        g[n] = power(f[n], MOD - 2);
        for (int i = n; i > 0; --i) g[i - 1] = g[i] * i % MOD;
    }
    long long operator()(long long n, long long k) const {
        if (k < 0 || n < 0 || k > n) return 0;
        return f[n] * g[k] % MOD * g[n - k] % MOD;
    }
};
