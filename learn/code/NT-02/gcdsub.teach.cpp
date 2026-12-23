// Subarrays with gcd above 1, teaching version.
// Input: n, then n integers a_i (1 <= a_i <= 10^9). Output: the number of contiguous subarrays whose gcd is greater than 1.
#include <iostream>
#include <numeric>
#include <utility>
#include <vector>

// [region solve]
// For a fixed right end r, the gcds of a[l..r] over all l change at most log2(a_r) times as l moves left,
// because each change divides the value by at least 2. Keep those distinct gcds with how many l give each.
long long subarraysWithGcdAboveOne(const std::vector<long long>& a) {
    std::vector<std::pair<long long, long long>> groups;   // (gcd value, number of left ends), oldest left end first
    long long total = 0;
    for (long long x : a) {
        std::vector<std::pair<long long, long long>> next;
        for (auto [g, count] : groups) {
            long long h = std::gcd(g, x);
            if (!next.empty() && next.back().first == h) next.back().second += count;   // merge equal neighbours
            else next.push_back({h, count});
        }
        if (!next.empty() && next.back().first == x) next.back().second += 1;
        else next.push_back({x, 1});                       // the subarray [r, r]
        groups = next;
        for (auto [g, count] : groups)
            if (g > 1) total += count;
    }
    return total;
}
// [endregion]

int main() {
    int n;
    std::cin >> n;
    std::vector<long long> a(n);
    for (auto& x : a) std::cin >> x;
    std::cout << subarraysWithGcdAboveOne(a) << "\n";
}
