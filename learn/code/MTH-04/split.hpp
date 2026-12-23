#pragma once

// [region even]
// Largest product of k positive whole numbers with sum s (k <= s), taken modulo 1e9+7.
// The parts must differ by at most 1.
inline long long power_mod(long long base, long long exp, long long mod) {
    long long result = 1 % mod;
    base %= mod;
    for (; exp > 0; exp >>= 1) {
        if (exp & 1) result = result * base % mod;
        base = base * base % mod;
    }
    return result;
}
inline long long best_product(long long s, long long k) {
    const long long mod = 1'000'000'007;
    long long low = s / k, bigger = s % k;  // `bigger` parts get low + 1
    return power_mod(low + 1, bigger, mod) * power_mod(low, k - bigger, mod) % mod;
}
// [endregion]
