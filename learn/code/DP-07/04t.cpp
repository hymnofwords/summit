#include <algorithm>
#include <iostream>
#include <string>
#include <utility>
#include <vector>
int main() {
    int n = 5;
    std::vector<long long> cost = {0, 4, 6, 3, 7, 5, 0};
    std::vector<std::vector<std::pair<int, long long>>> ending(n + 1);
    ending[2].push_back({1, 5});
    ending[3].push_back({2, 4});
    ending[5].push_back({4, 9});
    std::vector<long long> value(n + 2, 0);
    std::cout << "| Site i | Penalties that arrive | Candidates for latest post 0 to i − 1 | dp of i |\n|---|---|---|---|\n";
    for (int i = 1; i <= n + 1; ++i) {
        std::string note;
        for (auto [l, w] : ending[i - 1]) {
            for (int j = 0; j < l; ++j) value[j] += w;
            note += "stretch " + std::to_string(l) + ".." + std::to_string(i - 1) + ": +" + std::to_string(w) + " to 0.." + std::to_string(l - 1);
        }
        long long dp = cost[i] + *std::min_element(value.begin(), value.begin() + i);
        std::cout << "| " << i << " | " << (note.empty() ? "none" : note) << " | ";
        for (int j = 0; j < i; ++j) std::cout << value[j] << (j + 1 < i ? " " : "");
        value[i] = dp;
        std::cout << " | " << dp << " |\n";
    }
}
