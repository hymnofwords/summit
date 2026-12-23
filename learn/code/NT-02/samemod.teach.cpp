// Same remainder, teaching version.
// Input: n, then n integers (may be negative). Output: the largest m >= 1 such that all numbers leave the same remainder
// when divided by m (floor remainder), or 0 if the numbers are all equal (then every m works).
#include <iostream>
#include <numeric>
#include <vector>

// [region solve]
// a_i and a_j leave the same remainder modulo m exactly when m divides a_i - a_j, so the answer is the gcd of the differences.
long long largestSharedModulus(const std::vector<long long>& a) {
    long long g = 0;
    for (size_t i = 1; i < a.size(); ++i) g = std::gcd(g, a[i] - a[0]);   // std::gcd works on the absolute values
    return g;                                                           // g stays 0 when every difference is 0
}
// [endregion]

int main() {
    int n;
    std::cin >> n;
    std::vector<long long> a(n);
    for (auto& x : a) std::cin >> x;
    std::cout << largestSharedModulus(a) << "\n";
}
