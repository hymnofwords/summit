// Weight of a mask, teaching version.
// Input: n (1 <= n <= 40) and the weights w_0..w_{n-1} (1 <= w <= 10^9), then q and q masks (0 <= mask < 2^n).
// Output per query: the sum of w_i over the set bits i of the mask.
#include <iostream>
#include <vector>

// [region solve]
typedef long long ll;

// Visit only the one-bits: find the lowest one (its index is the number of trailing zeros), add its weight,
// then clear it with mask & (mask - 1). The loop runs popcount(mask) times, not n times.
ll maskWeight(ll mask, const std::vector<ll>& w) {
    ll total = 0;
    while (mask) {
        total += w[__builtin_ctzll(mask)];
        mask &= mask - 1;
    }
    return total;
}
// [endregion]

int main() {
    int n, q;
    std::cin >> n;
    std::vector<ll> w(n);
    for (auto& x : w) std::cin >> x;
    std::cin >> q;
    while (q--) {
        ll mask;
        std::cin >> mask;
        std::cout << maskWeight(mask, w) << "\n";
    }
}
