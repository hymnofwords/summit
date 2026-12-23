// Sums of products over k-element subsets, teaching version.
// Input: n and K, then n integers a_i (|a_i| <= 10^18; 1 <= K <= n <= 2000). Output: e_1 ... e_K on one line, where e_j is the sum, over
// all subsets of j positions, of the product of the chosen numbers, modulo 1000000007 (each in 0..MOD-1).
#include <iostream>
#include <vector>

// [region solve]
const long long MOD = 1'000'000'007;

// e[j] = sum of products of all j-element subsets of the numbers seen so far.
// A new number a either stays out of the subset (e[j] stays) or joins a (j-1)-subset (add a * e[j-1]).
// Going j downwards means e[j-1] is still the OLD value when we use it.
std::vector<long long> subsetProducts(const std::vector<long long>& a, int K) {
    std::vector<long long> e(K + 1, 0);
    e[0] = 1;                                             // the empty subset has product 1
    for (long long x : a) {
        long long r = (x % MOD + MOD) % MOD;              // negative numbers into 0..MOD-1
        for (int j = K; j >= 1; --j) e[j] = (e[j] + r * e[j - 1]) % MOD;
    }
    return e;
}
// [endregion]

int main() {
    int n, K;
    std::cin >> n >> K;
    std::vector<long long> a(n);
    for (auto& x : a) std::cin >> x;
    std::vector<long long> e = subsetProducts(a, K);
    for (int j = 1; j <= K; ++j) std::cout << e[j] << (j < K ? ' ' : '\n');
}
