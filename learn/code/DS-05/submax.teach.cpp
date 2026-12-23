// Richest plot, teaching version.
// Input: n m, then an n x m grid of integers. Output: the largest sum of any non-empty rectangle of cells.
#include <algorithm>
#include <climits>
#include <iostream>
#include <vector>

// [region solve]
long long bestRectangle(const std::vector<std::vector<long long>>& g) {
    int n = (int)g.size(), m = (int)g[0].size();
    long long best = LLONG_MIN;
    for (int top = 0; top < n; ++top) {
        std::vector<long long> col(m, 0);        // col[c] = sum of column c over rows top..bottom
        for (int bottom = top; bottom < n; ++bottom) {
            for (int c = 0; c < m; ++c) col[c] += g[bottom][c];
            long long cur = 0;                   // the best stretch of col that ends at the current column
            for (int c = 0; c < m; ++c) {
                cur = std::max(col[c], cur + col[c]);
                best = std::max(best, cur);
            }
        }
    }
    return best;
}
// [endregion]

int main() {
    int n, m;
    std::cin >> n >> m;
    std::vector<std::vector<long long>> g(n, std::vector<long long>(m));
    for (auto& row : g) for (auto& x : row) std::cin >> x;
    std::cout << bestRectangle(g) << "\n";
}
