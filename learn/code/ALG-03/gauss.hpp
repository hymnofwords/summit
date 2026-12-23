#pragma once
#include <cstdint>
#include <utility>
#include <vector>

// [region solve]
// Each row is one equation: bits 0..m-1 are coefficients, bit m is the right side.
struct Solution {
    bool possible;
    int free_variables;      // the number of solutions is 2^free_variables
    std::uint64_t one;       // one solution, with free variables set to 0
};

Solution solve_gf2(std::vector<std::uint64_t> rows, int m) {
    std::vector<int> column_of;  // column_of[r] = pivot column of row r
    std::size_t done = 0;
    for (int col = 0; col < m && done < rows.size(); ++col) {
        std::size_t r = done;
        while (r < rows.size() && !((rows[r] >> col) & 1)) ++r;
        if (r == rows.size()) continue;  // nobody mentions it: a free variable
        std::swap(rows[done], rows[r]);
        for (std::size_t i = 0; i < rows.size(); ++i)
            if (i != done && ((rows[i] >> col) & 1)) rows[i] ^= rows[done];
        column_of.push_back(col);
        ++done;
    }
    Solution s{true, m - static_cast<int>(done), 0};
    for (std::size_t i = done; i < rows.size(); ++i)
        if ((rows[i] >> m) & 1) s.possible = false;  // says 0 = 1
    for (std::size_t i = 0; i < done; ++i)
        if ((rows[i] >> m) & 1) s.one |= 1ULL << column_of[i];
    return s;
}
// [endregion]
