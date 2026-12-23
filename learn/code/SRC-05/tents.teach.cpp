// Tents on a line, teaching version.
// Input: n k, then n distinct positions. Choose k of them so that the smallest gap between two chosen
// neighbours is as large as possible. Output that gap. Guaranteed: 2 <= k <= n.
#include <algorithm>
#include <iostream>
#include <vector>

// [region solve]
// Can k tents be placed with every two neighbours at least d apart? Positions are sorted.
bool canPlace(const std::vector<long long>& pos, int k, long long d) {
    int placed = 1;                          // the leftmost position always goes first
    long long last = pos[0];
    for (long long x : pos) {
        if (x - last >= d) {                 // far enough from the last tent: take it
            ++placed;
            last = x;
        }
    }
    return placed >= k;
}

// Largest d with canPlace(d). canPlace is true for small d and false for large d.
long long widestGap(std::vector<long long> pos, int k) {
    std::sort(pos.begin(), pos.end());
    long long lo = 0;                                                  // gap 0 always works (a "yes", imaginary)
    long long hi = (pos.back() - pos.front()) / (k - 1) + 1;           // one more than the biggest conceivable gap: a "no"
    while (hi - lo > 1) {
        long long mid = lo + (hi - lo) / 2;
        if (canPlace(pos, k, mid)) lo = mid;                           // mid works: the answer is mid or higher
        else hi = mid;                                                 // mid fails: the answer is lower
    }
    return lo;
}
// [endregion]

int main() {
    int n, k;
    std::cin >> n >> k;
    std::vector<long long> pos(n);
    for (auto& x : pos) std::cin >> x;
    std::cout << widestGap(pos, k) << "\n";
}
