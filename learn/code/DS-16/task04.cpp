#include <iostream>
#include "sums.hpp"
// Two teams: parcels in k kinds. Split every parcel between two vans as evenly as possible.
int main() {
    int k;
    std::cin >> k;
    std::vector<std::pair<int, int>> kinds(k);
    long long all = 0;
    for (auto& [w, c] : kinds) {
        std::cin >> w >> c;
        all += 1LL * w * c;
    }
    Best best = best_total(kinds, static_cast<int>(all / 2));
    std::cout << all - 2LL * best.total << '\n';
}
