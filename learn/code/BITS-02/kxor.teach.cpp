// Subarrays with a given xor, teaching version.
// Input: n and K, then n integers a_i (0 <= a_i, K < 2^30). Output: the number of subarrays whose xor is exactly K.
#include <iostream>
#include <map>
#include <vector>

// [region solve]
typedef long long ll;

// P[j] is the xor of the first j numbers. The subarray (i, j] has xor P[j] ^ P[i]. It equals K exactly when P[i] == P[j] ^ K,
// so for each prefix, count the earlier prefixes with that value.
ll subarraysWithXor(const std::vector<int>& a, int K) {
    std::map<int, ll> seen;
    seen[0] = 1;                       // the empty prefix
    int prefix = 0;
    ll answer = 0;
    for (int x : a) {
        prefix ^= x;
        auto it = seen.find(prefix ^ K);
        if (it != seen.end()) answer += it->second;
        ++seen[prefix];
    }
    return answer;
}
// [endregion]

int main() {
    int n, K;
    std::cin >> n >> K;
    std::vector<int> a(n);
    for (auto& x : a) std::cin >> x;
    std::cout << subarraysWithXor(a, K) << "\n";
}
