// Range sums modulo 10^9+7, teaching version.
// Input: n and q, then n numbers a_i (0 <= a_i <= 10^18), then q queries "l r" (1 <= l <= r <= n).
// Output per query: (a_l + ... + a_r) mod 1000000007.
#include <iostream>
#include <vector>

// [region solve]
const long long MOD = 1'000'000'007;

// prefix[i] = (a_1 + ... + a_i) mod MOD. Each a is reduced before it is added.
std::vector<long long> prefixSums(const std::vector<long long>& a) {
    std::vector<long long> prefix(a.size() + 1, 0);
    for (size_t i = 0; i < a.size(); ++i) prefix[i + 1] = (prefix[i] + a[i] % MOD) % MOD;
    return prefix;
}

// Subtracting two remainders can go negative: add MOD before the final %.
long long rangeSum(const std::vector<long long>& prefix, int l, int r) {
    return (prefix[r] - prefix[l - 1] + MOD) % MOD;
}
// [endregion]

int main() {
    int n, q;
    std::cin >> n >> q;
    std::vector<long long> a(n);
    for (auto& x : a) std::cin >> x;
    std::vector<long long> prefix = prefixSums(a);
    while (q--) {
        int l, r;
        std::cin >> l >> r;
        std::cout << rangeSum(prefix, l, r) << "\n";
    }
}
