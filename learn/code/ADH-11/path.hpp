#pragma once
#include <vector>

// [region solve]
// Players 0..n-1, every pair has a winner. beats(a, b) asks the judge about one pair.
// Returns a line-up in which each player beats the next one.
template <class Ask>
std::vector<int> lineUp(int n, Ask beats) {
    std::vector<int> line;
    for (int x = 0; x < n; ++x) {
        int lo = 0, hi = static_cast<int>(line.size());         // x will go before index lo..hi
        // Kept true: (lo == 0 or line[lo-1] beats x) and (hi == size or x beats line[hi]).
        while (lo < hi) {
            int mid = lo + (hi - lo) / 2;
            if (beats(line[mid], x)) lo = mid + 1;
            else hi = mid;
        }
        line.insert(line.begin() + lo, x);
    }
    return line;
}
// [endregion]

// Most questions lineUp can ask for n players.
inline long long lineUpLimit(int n) {
    long long total = 0;
    for (int k = 1; k < n; ++k)
        for (int p = 1; p <= k; p *= 2) ++total;                // ceil(log2(k + 1))
    return total;
}
