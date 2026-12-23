// Sort by number of ones, teaching version.
// Input: n, then n integers a_i (0 <= a_i <= 10^18). Output: the numbers sorted by popcount (fewest ones first), ties by value.
#include <algorithm>
#include <iostream>
#include <vector>

// [region solve]
typedef long long ll;

// The number of set bits in a 64-bit value.
int ones(ll x) { return __builtin_popcountll(x); }

// Compare first by popcount, then by value: a comparator that returns true when a must come before b.
bool before(ll a, ll b) {
    if (ones(a) != ones(b)) return ones(a) < ones(b);
    return a < b;
}
// [endregion]

int main() {
    int n;
    std::cin >> n;
    std::vector<ll> a(n);
    for (auto& x : a) std::cin >> x;
    std::sort(a.begin(), a.end(), before);
    for (int i = 0; i < n; ++i) std::cout << a[i] << (i + 1 < n ? ' ' : '\n');
}
