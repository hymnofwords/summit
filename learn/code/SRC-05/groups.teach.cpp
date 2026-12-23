// Photo groups, teaching version.
// Input: n k, then n heights in line order. Cut the line into at most k groups of neighbours.
// The spread of a group is its tallest minus its shortest. Output the smallest possible largest spread.
#include <algorithm>
#include <iostream>
#include <vector>

// [region solve]
// How many groups does the greedy walk need if no group may have a spread above d?
int groupsNeeded(const std::vector<long long>& h, long long d) {
    int groups = 1;
    long long low = h[0], high = h[0];            // the group being filled: its shortest and tallest so far
    for (long long x : h) {
        long long newLow = std::min(low, x), newHigh = std::max(high, x);
        if (newHigh - newLow > d) {               // x does not fit: close the group and start a new one with x
            ++groups;
            low = high = x;
        } else {
            low = newLow;
            high = newHigh;
        }
    }
    return groups;
}

// Smallest d with groupsNeeded(d) <= k.
long long smallestSpread(const std::vector<long long>& h, int k) {
    long long lo = -1;                                                              // a spread that is too small (imaginary)
    long long hi = *std::max_element(h.begin(), h.end()) - *std::min_element(h.begin(), h.end());   // one group is enough
    while (hi - lo > 1) {
        long long mid = lo + (hi - lo) / 2;
        if (groupsNeeded(h, mid) <= k) hi = mid;      // mid is allowed: the answer is mid or lower
        else lo = mid;                                // too many groups: the answer is higher
    }
    return hi;
}
// [endregion]

int main() {
    int n, k;
    std::cin >> n >> k;
    std::vector<long long> h(n);
    for (auto& x : h) std::cin >> x;
    std::cout << smallestSpread(h, k) << "\n";
}
