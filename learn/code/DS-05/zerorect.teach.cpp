// Quiet plots, teaching version.
// Input: n m, then an n x m grid of integers. Output: how many rectangles of cells (at least one cell) add up to zero.
#include <iostream>
#include <map>
#include <vector>

// [region solve]
long long countZeroRectangles(const std::vector<std::vector<long long>>& g) {
    int n = (int)g.size(), m = (int)g[0].size();
    long long count = 0;
    for (int top = 0; top < n; ++top) {
        std::vector<long long> col(m, 0);
        for (int bottom = top; bottom < n; ++bottom) {
            for (int c = 0; c < m; ++c) col[c] += g[bottom][c];
            std::map<long long, long long> seen;               // squashed into one row, count zero-sum stretches as before
            seen[0] = 1;
            long long balance = 0;
            for (int c = 0; c < m; ++c) {
                balance += col[c];
                count += seen[balance];
                ++seen[balance];
            }
        }
    }
    return count;
}
// [endregion]

int main() {
    int n, m;
    std::cin >> n >> m;
    std::vector<std::vector<long long>> g(n, std::vector<long long>(m));
    for (auto& row : g) for (auto& x : row) std::cin >> x;
    std::cout << countZeroRectangles(g) << "\n";
}
