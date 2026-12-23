// Shortest enough stretch, teaching version.
// Input: n S, then n integers a_i >= 0. Output: the length of the shortest contiguous segment with sum >= S, or -1 if none.
#include <algorithm>
#include <iostream>
#include <vector>

// [region solve]
// A longer segment never has a smaller sum (values are non-negative), so "enough" can only be gained by growing.
// Grow on the right until the sum is enough, then shrink on the left as long as it stays enough.
int shortestEnough(const std::vector<long long>& a, long long S) {
    int n = (int)a.size();
    int best = n + 1;                            // n + 1 means "none found yet"
    long long sum = 0;
    int l = 0;
    for (int r = 0; r < n; ++r) {
        sum += a[r];
        while (sum >= S) {                       // [l, r] is enough: record it, then try a shorter one from the left
            best = std::min(best, r - l + 1);
            sum -= a[l];
            ++l;
        }
    }
    return best == n + 1 ? -1 : best;
}
// [endregion]

int main() {
    int n;
    long long S;
    std::cin >> n >> S;
    std::vector<long long> a(n);
    for (auto& x : a) std::cin >> x;
    std::cout << shortestEnough(a, S) << "\n";
}
