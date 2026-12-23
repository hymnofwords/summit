// Closest load, teaching version.
// Input: n and T (1 <= n <= 36, |T| <= 10^14), then n integers a_i (|a_i| <= 10^12).
// Output: the smallest possible value of |s - T| where s is the sum of some subset of the numbers (the empty subset has sum 0).
#include <algorithm>
#include <cstdlib>
#include <iostream>
#include <vector>

// [region solve]
typedef long long ll;

// All 2^k subset sums of a list of k numbers.
std::vector<ll> allSums(const std::vector<ll>& a) {
    std::vector<ll> sums = {0};
    for (ll x : a) {
        size_t size = sums.size();
        for (size_t i = 0; i < size; ++i) sums.push_back(sums[i] + x);       // every old subset, with and without x
    }
    return sums;
}

// The index of the first element of the sorted list v that is at least x (v.size() if there is none): a binary search.
size_t firstAtLeast(const std::vector<ll>& v, ll x) {
    size_t lo = 0, hi = v.size();                             // the answer lies in [lo, hi]
    while (lo < hi) {
        size_t mid = (lo + hi) / 2;
        if (v[mid] < x) lo = mid + 1; else hi = mid;
    }
    return lo;
}

ll closest(const std::vector<ll>& a, ll T) {
    size_t half = a.size() / 2;
    std::vector<ll> left = allSums(std::vector<ll>(a.begin(), a.begin() + half));
    std::vector<ll> right = allSums(std::vector<ll>(a.begin() + half, a.end()));
    std::sort(right.begin(), right.end());
    ll best = std::llabs(T);                                  // the empty subset
    for (ll s : left) {
        // The right half should supply about T - s: look at its sums just below and just above that target.
        size_t i = firstAtLeast(right, T - s);
        if (i < right.size()) best = std::min(best, std::llabs(s + right[i] - T));
        if (i > 0) best = std::min(best, std::llabs(s + right[i - 1] - T));
    }
    return best;
}
// [endregion]

int main() {
    int n;
    ll T;
    std::cin >> n >> T;
    std::vector<ll> a(n);
    for (ll& x : a) std::cin >> x;
    std::cout << closest(a, T) << "\n";
}
