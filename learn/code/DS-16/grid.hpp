#pragma once
#include <bitset>
#include <string>
#include <vector>

// [region rows]
constexpr int WIDTH = 2048;
using Row = std::bitset<WIDTH>;

// Bit c is column c, so shifting RIGHT brings column c+d to position c.
inline std::vector<Row> pack(const std::vector<std::string>& grid) {
    std::vector<Row> rows(grid.size());
    for (std::size_t r = 0; r < grid.size(); ++r)
        for (std::size_t c = 0; c < grid[r].size(); ++c) rows[r][c] = grid[r][c] == '#';
    return rows;
}
// [endregion]

// [region stamp]
// Places where the stamp fits. Stamp cells: '#' must be black, '.' must be white, '?' anything.
inline long long count_stamp(const std::vector<std::string>& grid, const std::vector<std::string>& stamp) {
    int height = static_cast<int>(grid.size()), width = static_cast<int>(grid[0].size());
    int h = static_cast<int>(stamp.size()), w = static_cast<int>(stamp[0].size());
    if (h > height || w > width) return 0;
    std::vector<Row> black = pack(grid);
    Row starts;                                    // columns where a stamp of width w still fits
    starts.set();
    starts >>= WIDTH - (width - w + 1);
    long long total = 0;
    for (int top = 0; top + h <= height; ++top) {
        Row alive = starts;                        // every column is a candidate
        for (int i = 0; i < h; ++i)
            for (int j = 0; j < w; ++j) {
                if (stamp[i][j] == '#') alive &= black[top + i] >> j;
                if (stamp[i][j] == '.') alive &= ~black[top + i] >> j;
            }
        total += static_cast<long long>(alive.count());
    }
    return total;
}
// [endregion]

// [region squares]
// Axis-parallel squares whose four corners are black.
inline long long count_squares(const std::vector<std::string>& grid) {
    std::vector<Row> row = pack(grid);
    long long total = 0;
    for (std::size_t a = 0; a < row.size(); ++a)
        for (std::size_t b = a + 1; b < row.size(); ++b) {
            Row both = row[a] & row[b];            // columns black in the top and bottom row
            total += static_cast<long long>((both & (both >> (b - a))).count());
        }
    return total;
}
// [endregion]
