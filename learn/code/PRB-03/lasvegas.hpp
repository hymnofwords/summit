#pragma once
#include <random>
#include <utility>
#include <vector>

// [region cut]
// Colours the vertices 0/1 so that at least half of the edges join two colours.
// Always correct when it returns; the number of attempts is random.
inline std::vector<int> half_cut(int n, const std::vector<std::pair<int, int>>& edges, std::mt19937& rng,
                                 int* attempts = nullptr) {
    std::vector<int> colour(n);
    while (true) {
        for (int& c : colour) c = static_cast<int>(rng() & 1);
        if (attempts) ++*attempts;
        std::size_t across = 0;
        for (auto [u, v] : edges) across += colour[u] != colour[v];
        if (2 * across >= edges.size()) return colour;
    }
}
// [endregion]

// [region uniform]
// Uniform value in [0, m) from fair bits: draw enough bits, reject values that are too large.
template <class Bit>
int uniform_from_bits(int m, Bit&& bit) {
    int width = 0;
    while ((1 << width) < m) ++width;
    while (true) {
        int y = 0;
        for (int i = 0; i < width; ++i) y = 2 * y + bit();
        if (y < m) return y;
    }
}
// [endregion]
