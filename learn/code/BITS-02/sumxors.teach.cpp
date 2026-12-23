// Sum of subarray xors, teaching version.
// Input: n, then n integers a_i (0 <= a_i < 2^30). Output: the sum, over all subarrays, of the xor of the subarray, modulo 1000000007.
#include <iostream>
#include <vector>

// [region solve]
typedef long long ll;
const ll MOD = 1'000'000'007;

// Work one bit at a time. The xor of the subarray (i, j] has bit b set exactly when the prefix xors P[i] and P[j] differ at bit b.
// So for each bit, count prefixes with the bit 0 and with the bit 1: every (0, 1) pair is one subarray whose xor has that bit.
ll sumOfSubarrayXors(const std::vector<int>& a) {
    ll answer = 0;
    for (int b = 0; b < 30; ++b) {
        ll zeros = 1, ones = 0;                      // the empty prefix has bit 0
        int prefix = 0;
        for (int x : a) {
            prefix ^= x;
            if (prefix >> b & 1) ++ones; else ++zeros;
        }
        ll pairs = zeros * ones % MOD;               // up to about 10^10 pairs, reduce before multiplying by the bit value
        answer = (answer + pairs * ((1LL << b) % MOD)) % MOD;
    }
    return answer;
}
// [endregion]

int main() {
    int n;
    std::cin >> n;
    std::vector<int> a(n);
    for (auto& x : a) std::cin >> x;
    std::cout << sumOfSubarrayXors(a) << "\n";
}
