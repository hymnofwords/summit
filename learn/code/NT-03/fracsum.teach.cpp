// Sum of fractions modulo a prime, teaching version.
// Input: p and n, then n lines "a b" (prime p <= 10^9+7, 0 <= a <= 10^18, 1 <= b < p). Output: (a_1/b_1 + ... + a_n/b_n) mod p.
#include <iostream>
#include <vector>

// [region solve]
long long power(long long base, long long e, long long p) {
    long long result = 1 % p;
    base %= p;
    while (e > 0) {
        if (e & 1) result = result * base % p;
        base = base * base % p;
        e >>= 1;
    }
    return result;
}

// a / b = a * b^(p-2): one modular power per fraction, about 30 squarings each.
long long sumOfFractions(const std::vector<long long>& a, const std::vector<long long>& b, long long p) {
    long long sum = 0;
    for (size_t i = 0; i < a.size(); ++i)
        sum = (sum + a[i] % p * power(b[i], p - 2, p)) % p;
    return sum;
}
// [endregion]

int main() {
    long long p;
    int n;
    std::cin >> p >> n;
    std::vector<long long> a(n), b(n);
    for (int i = 0; i < n; ++i) std::cin >> a[i] >> b[i];
    std::cout << sumOfFractions(a, b, p) << "\n";
}
