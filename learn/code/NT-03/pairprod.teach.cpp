// Sum of pairwise products modulo 10^9+7, teaching version.
// Input: n, then n integers a_i (0 <= a_i <= 10^18). Output: the sum of a_i * a_j over all pairs i < j, modulo 1000000007.
#include <iostream>
#include <vector>

// [region solve]
const long long MOD = 1'000'000'007;

// Walk left to right. "seen" holds the sum of all earlier numbers (reduced), so every new a
// pairs with all of them at once: a * seen. Reduce the input first: a can be 10^18.
long long pairProducts(const std::vector<long long>& a) {
    long long seen = 0, answer = 0;
    for (long long x : a) {
        long long r = x % MOD;                // now 0 <= r < MOD, so r * seen < 1.1 * 10^18
        answer = (answer + r * seen) % MOD;
        seen = (seen + r) % MOD;
    }
    return answer;
}
// [endregion]

int main() {
    int n;
    std::cin >> n;
    std::vector<long long> a(n);
    for (auto& x : a) std::cin >> x;
    std::cout << pairProducts(a) << "\n";
}
