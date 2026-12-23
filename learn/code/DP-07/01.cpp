// Docks 0..m-1 from west to east. From dock k you may only reach dock j >= k.
// Moving costs walk per dock, landing at dock j on crossing i costs fee[i][j].
#include <algorithm>
#include <climits>
#include <iostream>
#include <vector>

// [region main]
int main() {
    int crossings, docks;
    long long walk;
    std::cin >> crossings >> docks >> walk;
    std::vector<long long> best(docks);                 // best[j]: cheapest trip so far ending at dock j
    for (auto& cost : best) std::cin >> cost;           // first crossing: any dock, fee only
    for (int i = 1; i < crossings; ++i) {
        long long cheapestStart = LLONG_MAX;            // min of best[k] - walk * k over k <= j
        for (int j = 0; j < docks; ++j) {
            long long fee;
            std::cin >> fee;
            cheapestStart = std::min(cheapestStart, best[j] - walk * j);   // read the OLD best[j] first
            best[j] = cheapestStart + walk * j + fee;                      // then overwrite it
        }
    }
    std::cout << *std::min_element(best.begin(), best.end()) << '\n';
}
// [endregion]
