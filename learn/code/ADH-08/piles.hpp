#pragma once
#include <cstdlib>
#include <numeric>
#include <vector>

// Piles of coins stand in a row. One move carries one coin to a neighbouring pile.
// Make all piles equal (the total is a multiple of the number of piles).
// [region count]
long long fewest_carries(const std::vector<long long>& pile) {
    long long n = static_cast<long long>(pile.size());
    long long share = std::accumulate(pile.begin(), pile.end(), 0LL) / n;
    long long flow = 0, moves = 0;
    for (long long x : pile) {
        flow += x - share;          // coins that must cross the gap after this pile
        moves += std::llabs(flow);
    }
    return moves;
}
// [endregion]

// [region play]
// The moves themselves, one coin at a time, never taking from an empty pile.
std::vector<std::pair<int, int>> carry_plan(std::vector<long long> pile) {
    int n = static_cast<int>(pile.size());
    long long share = std::accumulate(pile.begin(), pile.end(), 0LL) / n, flow = 0;
    std::vector<long long> across(n, 0);     // across[i] > 0: i -> i+1
    for (int i = 0; i < n; ++i) across[i] = flow += pile[i] - share;
    std::vector<std::pair<int, int>> moves;
    bool moved = true;
    while (moved) {
        moved = false;
        for (int i = 0; i + 1 < n; ++i) {
            if (across[i] > 0 && pile[i] > 0) {
                --pile[i]; ++pile[i + 1]; --across[i];
                moves.push_back({i, i + 1}); moved = true;
            } else if (across[i] < 0 && pile[i + 1] > 0) {
                ++pile[i]; --pile[i + 1]; ++across[i];
                moves.push_back({i + 1, i}); moved = true;
            }
        }
    }
    return moves;
}
// [endregion]
