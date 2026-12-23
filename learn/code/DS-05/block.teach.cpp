// Best block, teaching version.
// Input: n m k, then an n x m grid of integers. Output: the largest sum of any k x k block of cells.
#include <algorithm>
#include <climits>
#include <iostream>
#include <vector>

// [region solve]
// pre[i][j] = sum of the cells in rows 0..i-1 and columns 0..j-1 (the rectangle from the top-left corner).
long long bestBlock(const std::vector<std::vector<long long>>& g, int k) {
    int n = (int)g.size(), m = (int)g[0].size();
    std::vector<std::vector<long long>> pre(n + 1, std::vector<long long>(m + 1, 0));
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= m; ++j)
            pre[i][j] = pre[i - 1][j] + pre[i][j - 1] - pre[i - 1][j - 1] + g[i - 1][j - 1];
    long long best = LLONG_MIN;
    for (int i = k; i <= n; ++i)                 // (i, j) is the bottom-right corner, exclusive
        for (int j = k; j <= m; ++j) {
            long long s = pre[i][j] - pre[i - k][j] - pre[i][j - k] + pre[i - k][j - k];
            best = std::max(best, s);
        }
    return best;
}
// [endregion]

int main() {
    int n, m, k;
    std::cin >> n >> m >> k;
    std::vector<std::vector<long long>> g(n, std::vector<long long>(m));
    for (auto& row : g) for (auto& x : row) std::cin >> x;
    std::cout << bestBlock(g, k) << "\n";
}
