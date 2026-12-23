// Same trip, but you may walk either way; each dock walked costs walk.
#include <algorithm>
#include <iostream>
#include <vector>

// [region main]
int main() {
    int crossings, docks;
    long long walk;
    std::cin >> crossings >> docks >> walk;
    std::vector<long long> best(docks);
    for (auto& cost : best) std::cin >> cost;
    for (int i = 1; i < crossings; ++i) {
        for (int j = 1; j < docks; ++j)                 // arrive from the west
            best[j] = std::min(best[j], best[j - 1] + walk);
        for (int j = docks - 2; j >= 0; --j)            // arrive from the east
            best[j] = std::min(best[j], best[j + 1] + walk);
        for (auto& cost : best) {
            long long fee;
            std::cin >> fee;
            cost += fee;
        }
    }
    std::cout << *std::min_element(best.begin(), best.end()) << '\n';
}
// [endregion]
