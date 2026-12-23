// Flower squares, teaching version.
// Input: n m T, then n rows of m characters, '1' for a flower and '0' for bare ground.
// Output: the smallest s such that some s x s square of the grid holds at least T flowers, or -1 if no square does. T >= 1.
#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

// [region solve]
// pre[i][j] = flowers in the top-left i x j rectangle of the grid.
std::vector<std::vector<int>> buildPrefix(const std::vector<std::string>& g) {
    int n = (int)g.size(), m = (int)g[0].size();
    std::vector<std::vector<int>> pre(n + 1, std::vector<int>(m + 1, 0));
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= m; ++j)
            pre[i][j] = pre[i - 1][j] + pre[i][j - 1] - pre[i - 1][j - 1] + (g[i - 1][j - 1] == '1');
    return pre;
}

// Is there an s x s square with at least T flowers? Each square costs four lookups.
bool someSquareHas(const std::vector<std::vector<int>>& pre, int n, int m, int s, int T) {
    for (int i = s; i <= n; ++i)
        for (int j = s; j <= m; ++j) {
            int flowers = pre[i][j] - pre[i - s][j] - pre[i][j - s] + pre[i - s][j - s];
            if (flowers >= T) return true;
        }
    return false;
}

int smallestSquare(const std::vector<std::string>& g, int T) {
    int n = (int)g.size(), m = (int)g[0].size();
    auto pre = buildPrefix(g);
    int biggest = std::min(n, m);
    if (!someSquareHas(pre, n, m, biggest, T)) return -1;       // even the largest square is too poor
    int lo = 0, hi = biggest;                                   // lo: too small (imaginary), hi: big enough
    while (hi - lo > 1) {
        int mid = lo + (hi - lo) / 2;
        if (someSquareHas(pre, n, m, mid, T)) hi = mid;         // a bigger square only adds flowers, so the answer is mid or smaller
        else lo = mid;
    }
    return hi;
}
// [endregion]

int main() {
    int n, m, T;
    std::cin >> n >> m >> T;
    std::vector<std::string> g(n);
    for (auto& row : g) std::cin >> row;
    std::cout << smallestSquare(g, T) << "\n";
}
