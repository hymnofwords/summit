// "Pairs within a budget". Input: n and a budget S, then n prices.
// Output: how many pairs of two different items cost at most S together.
#include <algorithm>
#include <iostream>
#include <vector>
int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n;
    long long budget;
    std::cin >> n >> budget;
    std::vector<long long> price(n);
    for (long long& p : price) std::cin >> p;
    // [region count]
    std::sort(price.begin(), price.end());           // the searches below need sorted prices
    long long pairs = 0;                              // up to n(n-1)/2, about 2*10^10: needs long long
    for (int i = 0; i < n; i++) {
        long long room = budget - price[i];           // the partner may cost at most this much
        // Partners are the items after i (each pair counted once) with price <= room.
        auto first = price.begin() + i + 1;           // first possible partner
        auto stop = std::upper_bound(first, price.end(), room);  // first partner that is too dear
        pairs += stop - first;                        // everything in between fits
    }
    std::cout << pairs << '\n';
    // [endregion]
    return 0;
}
