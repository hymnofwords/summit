// Quiet stretches, teaching version.
// Input: n, then n integers. Output: how many contiguous stretches (at least one element) add up to zero.
#include <iostream>
#include <map>
#include <vector>

// [region solve]
// Every pair of moments with the same balance gives one zero-sum stretch, so count the earlier moments with the same balance.
long long countZeroStretches(const std::vector<long long>& a) {
    std::map<long long, long long> seen;         // balance -> how many moments so far had it
    seen[0] = 1;                                 // the moment before the first entry
    long long balance = 0, count = 0;
    for (long long x : a) {
        balance += x;
        count += seen[balance];                  // each earlier moment with this balance starts one zero-sum stretch
        ++seen[balance];
    }
    return count;
}
// [endregion]

int main() {
    int n;
    std::cin >> n;
    std::vector<long long> a(n);
    for (auto& x : a) std::cin >> x;
    std::cout << countZeroStretches(a) << "\n";
}
