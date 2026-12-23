// All red, teaching version.
// Input: p (prime), then r, b, k: a bag holds r red and b blue balls, k balls are drawn without putting any back
// (0 <= k <= r + b < p, r + b <= 10^6, p <= 10^9+7). Output: the probability that all k are red, as a fraction a/b reduced
// modulo p, that is a * b^{-1} mod p.
#include <iostream>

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

// P = (r / T) * ((r-1) / (T-1)) * ... * ((r-k+1) / (T-k+1)),  with T = r + b.
// Multiply all numerators, multiply all denominators, divide once at the end.
long long allRed(long long r, long long b, long long k, long long p) {
    long long top = 1 % p, bottom = 1 % p, T = r + b;
    for (long long i = 0; i < k; ++i) {
        top = top * (((r - i) % p + p) % p) % p;           // r - i is 0 at i = r and then negative: the product stays 0
        bottom = bottom * ((T - i) % p) % p;
    }
    return top * power(bottom, p - 2, p) % p;
}
// [endregion]

int main() {
    long long p, r, b, k;
    std::cin >> p >> r >> b >> k;
    std::cout << allRed(r, b, k, p) << "\n";
}
