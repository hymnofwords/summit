#pragma once
#include <algorithm>
#include <numeric>
#include <utility>
#include <vector>

// Counters stand on whole-numbered cells of a line. One move takes two counters and
// steps one of them right and the other left. Gather them all on one cell.
// [region solve]
// Returns false if it cannot be done. Otherwise fills `moves` with pairs
// (counter that steps right, counter that steps left), as few as possible.
bool gather(std::vector<long long> at, std::vector<std::pair<int, int>>& moves) {
    moves.clear();
    int k = static_cast<int>(at.size());
    long long sum = std::accumulate(at.begin(), at.end(), 0LL);
    if (sum % k != 0) return false;          // the sum never changes, and k * target must equal it
    long long target = sum / k;
    int low = 0, high = 0;                   // next counter left of, and right of, the target
    while (true) {
        while (low < k && at[low] >= target) ++low;
        while (high < k && at[high] <= target) ++high;
        if (low == k) return true;           // nobody is below, so nobody is above
        ++at[low];                           // one step towards the target
        --at[high];                          // and one step towards it from the other side
        moves.push_back({low, high});
    }
}
// [endregion]

// [region count]
// When only the number of moves is wanted: add up the distance above the target.
long long fewest_moves(const std::vector<long long>& at) {
    long long k = static_cast<long long>(at.size());
    long long sum = std::accumulate(at.begin(), at.end(), 0LL);
    if (sum % k != 0) return -1;
    long long target = sum / k, moves = 0;
    for (long long x : at)
        if (x > target) moves += x - target;
    return moves;
}
// [endregion]
