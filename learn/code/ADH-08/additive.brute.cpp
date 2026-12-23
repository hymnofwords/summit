// Unknowns are all n*m cells. Write every rule as a linear equation and eliminate.
#include <cmath>
#include <iostream>
#include <vector>
int main() {
    int n, m, k;
    std::cin >> n >> m >> k;
    std::vector<std::vector<double>> e;
    auto row = [&] { return std::vector<double>(n * m + 1, 0.0); };
    for (int t = 0; t < k; ++t) {
        int r, c;
        double v;
        std::cin >> r >> c >> v;
        auto q = row();
        q[(r - 1) * m + c - 1] = 1;
        q[n * m] = v;
        e.push_back(q);
    }
    for (int i = 0; i + 1 < n; ++i)
        for (int j = 0; j + 1 < m; ++j) {
            auto q = row();
            q[i * m + j] += 1;
            q[(i + 1) * m + j + 1] += 1;
            q[i * m + j + 1] -= 1;
            q[(i + 1) * m + j] -= 1;
            e.push_back(q);
        }
    std::size_t top = 0;
    for (int col = 0; col < n * m && top < e.size(); ++col) {
        std::size_t p = top;
        for (std::size_t i = top; i < e.size(); ++i)
            if (std::fabs(e[i][col]) > std::fabs(e[p][col])) p = i;
        if (std::fabs(e[p][col]) < 1e-9) continue;
        std::swap(e[p], e[top]);
        for (std::size_t i = top + 1; i < e.size(); ++i) {
            double f = e[i][col] / e[top][col];
            for (int j = col; j <= n * m; ++j) e[i][j] -= f * e[top][j];
        }
        ++top;
    }
    bool good = true;
    for (std::size_t i = top; i < e.size(); ++i) good &= std::fabs(e[i][n * m]) < 1e-6;
    std::cout << (good ? "YES" : "NO") << '\n';
}
