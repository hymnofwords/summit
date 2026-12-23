// Passbook, teaching version.
// Input: n, then n integers (deposits and withdrawals). Output: the length of the longest contiguous stretch
// whose sum is zero, or 0 if there is none.
#include <algorithm>
#include <iostream>
#include <map>
#include <vector>

// [region solve]
// Two moments with the same balance mean that everything in between adds up to zero.
int longestZeroStretch(const std::vector<long long>& a) {
    std::map<long long, int> first;              // balance -> the first moment (number of entries read) it was seen
    first[0] = 0;                                // before any entry the balance is 0
    long long balance = 0;
    int best = 0;
    for (int i = 1; i <= (int)a.size(); ++i) {
        balance += a[i - 1];
        auto it = first.find(balance);
        if (it == first.end()) first[balance] = i;
        else best = std::max(best, i - it->second);   // the stretch (it->second, i] adds up to zero
    }
    return best;
}
// [endregion]

int main() {
    int n;
    std::cin >> n;
    std::vector<long long> a(n);
    for (auto& x : a) std::cin >> x;
    std::cout << longestZeroStretch(a) << "\n";
}
