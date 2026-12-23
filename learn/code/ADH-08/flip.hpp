#pragma once
#include <string>
#include <vector>

// Change the sign of whole rows and columns until no row sum and no column sum is negative.
// [region solve]
// Each entry of the result is 'r' or 'c' followed by the number of the line that was flipped.
std::vector<std::pair<char, int>> make_non_negative(std::vector<std::vector<long long>>& a) {
    int rows = static_cast<int>(a.size()), cols = static_cast<int>(a[0].size());
    std::vector<std::pair<char, int>> done;
    bool changed = true;
    while (changed) {
        changed = false;
        for (int r = 0; r < rows; ++r) {
            long long sum = 0;
            for (int c = 0; c < cols; ++c) sum += a[r][c];
            if (sum < 0) {
                for (int c = 0; c < cols; ++c) a[r][c] = -a[r][c];
                done.push_back({'r', r});
                changed = true;
            }
        }
        for (int c = 0; c < cols; ++c) {
            long long sum = 0;
            for (int r = 0; r < rows; ++r) sum += a[r][c];
            if (sum < 0) {
                for (int r = 0; r < rows; ++r) a[r][c] = -a[r][c];
                done.push_back({'c', c});
                changed = true;
            }
        }
    }
    return done;
}
// [endregion]
