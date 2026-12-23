#include <cstdint>
#include <iostream>
#include <random>
#include <utility>
#include <vector>
#include "read.hpp"

// [region rank]
constexpr std::int64_t P = 1'000'000'007;

std::int64_t power(std::int64_t a, std::int64_t e) {
    std::int64_t r = 1;
    for (; e; e /= 2, a = a * a % P)
        if (e % 2) r = r * a % P;
    return r;
}

int matching_size_by_rank(const Graph& g, unsigned seed) {
    int n = (int)g.size();
    std::mt19937 rng(seed);
    std::vector<std::vector<std::int64_t>> a(n, std::vector<std::int64_t>(n, 0));
    for (int v = 0; v < n; ++v)
        for (int w : g[v])
            if (v < w && a[v][w] == 0) {
                a[v][w] = 1 + (std::int64_t)(rng() % (P - 1));
                a[w][v] = P - a[v][w];
            }
    int rank = 0;
    for (int col = 0; col < n; ++col) {
        int row = rank;
        while (row < n && a[row][col] == 0) ++row;
        if (row == n) continue;
        std::swap(a[row], a[rank]);
        std::int64_t inv = power(a[rank][col], P - 2);
        for (int r = rank + 1; r < n; ++r) {
            std::int64_t f = a[r][col] * inv % P;
            for (int c = col; c < n; ++c) a[r][c] = (a[r][c] + (P - f) * a[rank][c]) % P;
        }
        ++rank;
    }
    return rank / 2;
}
// [endregion]

int main() {
    Graph g = read_graph();
    std::cout << matching_size_by_rank(g, 12345) << '\n';
}
