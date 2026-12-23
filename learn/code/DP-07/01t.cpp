#include <algorithm>
#include <climits>
#include <iostream>
#include <vector>
int main() {
    const long long walk = 2;
    std::vector<std::vector<long long>> fee = {{4, 9, 7, 8}, {9, 6, 3, 9}, {8, 9, 9, 1}};
    std::vector<long long> best = fee[0];
    std::cout << "| Crossing | Dock | Old best | best − 2·dock | Running minimum | New best |\n|---|---|---|---|---|---|\n";
    for (std::size_t i = 1; i < fee.size(); ++i) {
        long long low = LLONG_MAX;
        for (int j = 0; j < 4; ++j) {
            long long old = best[j];
            low = std::min(low, old - walk * j);
            best[j] = low + walk * j + fee[i][j];
            std::cout << "| " << i << " | " << j << " | " << old << " | " << old - walk * j << " | " << low << " | " << best[j] << " |\n";
        }
    }
    std::cout << "\nCheapest trip: " << *std::min_element(best.begin(), best.end()) << "\n";
}
