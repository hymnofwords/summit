// Matching switches, teaching version.
// Input: n, then n non-negative integers. Output: how many contiguous stretches have a XOR of zero.
#include <iostream>
#include <map>
#include <vector>

// [region solve]
// P[i] = a[0] ^ ... ^ a[i-1]. A stretch (j, i] has XOR P[i] ^ P[j], which is zero exactly when P[i] == P[j].
long long countXorZero(const std::vector<long long>& a) {
    std::map<long long, long long> seen;
    seen[0] = 1;
    long long prefix = 0, count = 0;
    for (long long x : a) {
        prefix ^= x;
        count += seen[prefix];
        ++seen[prefix];
    }
    return count;
}
// [endregion]

int main() {
    int n;
    std::cin >> n;
    std::vector<long long> a(n);
    for (auto& x : a) std::cin >> x;
    std::cout << countXorZero(a) << "\n";
}
