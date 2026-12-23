// Sums of at most two powers of two, teaching version.
// Input: n, then n integers a_i (1 <= a_i <= 10^18). Output: how many of them can be written as a sum of one or two distinct powers of two.
#include <iostream>

// [region solve]
typedef long long ll;

// x & (x - 1) clears the lowest set bit. Clear it twice: if nothing is left, x had at most two bits.
// (x >= 1, so x has at least one bit.)
bool atMostTwoBits(ll x) {
    x &= x - 1;                    // drop the lowest one-bit
    x &= x - 1;                    // drop the next one (nothing happens if x is already 0)
    return x == 0;
}
// [endregion]

int main() {
    int n;
    std::cin >> n;
    int count = 0;
    for (int i = 0; i < n; ++i) {
        ll a;
        std::cin >> a;
        count += atMostTwoBits(a);
    }
    std::cout << count << "\n";
}
