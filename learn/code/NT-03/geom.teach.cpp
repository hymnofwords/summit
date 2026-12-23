// Geometric sums modulo any M, teaching version.
// Input: q, then q lines "x n m" (0 <= x <= 10^18, 1 <= n <= 10^18, 1 <= m <= 10^9, m need not be prime).
// Output per query: (1 + x + x^2 + ... + x^{n-1}) mod m.   No division is allowed, because m can be composite.
#include <iostream>

// [region solve]
typedef unsigned long long ull;

// Walk the bits of n from the top. Keep two numbers for the current length k:
//   sum   = 1 + x + ... + x^{k-1}   and   power = x^k   (both mod m).
// Doubling the length:  sum' = sum * (1 + power),  power' = power * power.
// Adding one term:      sum' = sum + power,        power' = power * x.
ull geometricSum(ull x, ull n, ull m) {
    x %= m;
    ull sum = 0, power = 1 % m;                    // k = 0
    for (int bit = 63; bit >= 0; --bit) {
        sum = sum * ((1 + power) % m) % m;
        power = power * power % m;
        if (n >> bit & 1) {
            sum = (sum + power) % m;
            power = power * x % m;
        }
    }
    return sum;
}
// [endregion]

int main() {
    int q;
    std::cin >> q;
    while (q--) {
        ull x, n, m;
        std::cin >> x >> n >> m;
        std::cout << geometricSum(x, n, m) << "\n";
    }
}
