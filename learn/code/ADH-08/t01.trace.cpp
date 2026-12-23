#include <algorithm>
#include <cstdio>
#include <string>
#include "gather.hpp"
int main() {
    std::vector<long long> at{1, 2, 6, 7};
    std::vector<std::pair<int, int>> moves;
    gather(at, moves);
    long long target = 4, sum = 16;
    std::printf("| After move | Counters stand at | Sum | Total distance to cell 4 |\n|---|---|---:|---:|\n");
    auto row = [&](int step) {
        long long d = 0;
        sum = 0;
        for (auto x : at) { d += x > target ? x - target : target - x; sum += x; }
        std::printf("| %s | %lld, %lld, %lld, %lld | %lld | %lld |\n", step ? std::to_string(step).c_str() : "start",
                    at[0], at[1], at[2], at[3], sum, d);
    };
    row(0);
    int step = 0;
    for (auto [r, l] : moves) {
        ++at[r];
        --at[l];
        row(++step);
    }
    std::printf("\nMoves used: %zu. `fewest_moves` returns %lld for the same start.\n", moves.size(), fewest_moves({1, 2, 6, 7}));
}
