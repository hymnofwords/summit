#include <cstdio>
#include <cstdlib>
#include "orient.hpp"
// Six matches between five clubs. Shows the directions chosen and each club's balance.
int main() {
    std::vector<std::pair<int, int>> games{{0, 1}, {0, 2}, {0, 3}, {1, 2}, {3, 4}, {2, 3}};
    auto way = balance(5, games);
    std::printf("| Match | Played as home -> away |\n|---|---|\n");
    std::vector<int> diff(5, 0), degree(5, 0);
    for (std::size_t i = 0; i < way.size(); ++i) {
        auto [a, b] = way[i];
        std::printf("| %d-%d | %d -> %d |\n", games[i].first + 1, games[i].second + 1, a + 1, b + 1);
        ++diff[a], --diff[b], ++degree[a], ++degree[b];
    }
    std::printf("\n| Club | Matches | Home minus away |\n|---:|---:|---:|\n");
    for (int v = 0; v < 5; ++v) std::printf("| %d | %d | %d |\n", v + 1, degree[v], diff[v]);
}
