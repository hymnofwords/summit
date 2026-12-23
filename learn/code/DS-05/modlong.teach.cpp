// Round trips, teaching version.
// Input: n m, then n integers (possibly negative). Output: the length of the longest contiguous stretch whose sum
// is a multiple of m, or 0 if there is none.
#include <algorithm>
#include <iostream>
#include <map>
#include <vector>

// [region solve]
// The remainder of a sum is always taken in 0..m-1, also when the sum is negative.
long long modPositive(long long x, long long m) { return ((x % m) + m) % m; }

int longestMultiple(const std::vector<long long>& a, long long m) {
    std::map<long long, int> first;              // remainder of the balance -> first moment it appeared
    first[0] = 0;
    long long r = 0;                             // the balance, kept as a remainder
    int best = 0;
    for (int i = 1; i <= (int)a.size(); ++i) {
        r = modPositive(r + a[i - 1], m);
        auto it = first.find(r);
        if (it == first.end()) first[r] = i;
        else best = std::max(best, i - it->second);
    }
    return best;
}
// [endregion]

int main() {
    int n;
    long long m;
    std::cin >> n >> m;
    std::vector<long long> a(n);
    for (auto& x : a) std::cin >> x;
    std::cout << longestMultiple(a, m) << "\n";
}
