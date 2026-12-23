#pragma once
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <random>
#include <unordered_map>
#include <vector>

struct Point { long long x, y; };
inline long long square_gap(const Point& a, const Point& b) {
    return (a.x - b.x) * (a.x - b.x) + (a.y - b.y) * (a.y - b.y);
}

// [region closest]
// Smallest squared distance between two of the points. Coordinates in [0, 10^9], at least two points.
inline long long closest_pair(std::vector<Point> p, std::mt19937_64& rng, long long* inserts = nullptr) {
    std::shuffle(p.begin(), p.end(), rng);  // the order, not the input, decides the cost
    long long best = square_gap(p[0], p[1]), side = 0;
    std::unordered_map<std::uint64_t, std::vector<Point>> grid;
    auto key = [&](long long cx, long long cy) {
        return (static_cast<std::uint64_t>(cx + 1) << 32) | static_cast<std::uint64_t>(cy + 1);
    };
    auto put = [&](const Point& q) {
        grid[key(q.x / side, q.y / side)].push_back(q);
        if (inserts) ++*inserts;
    };
    auto rebuild = [&](std::size_t count) {
        side = static_cast<long long>(std::sqrt(static_cast<double>(best)));
        while (side * side < best) ++side;  // side >= the current best distance
        grid.clear();
        for (std::size_t j = 0; j < count; ++j) put(p[j]);
    };
    if (best == 0) return 0;
    rebuild(2);
    for (std::size_t i = 2; i < p.size(); ++i) {
        long long found = best, cx = p[i].x / side, cy = p[i].y / side;
        for (long long dx = -1; dx <= 1; ++dx)
            for (long long dy = -1; dy <= 1; ++dy) {
                auto cell = grid.find(key(cx + dx, cy + dy));
                if (cell == grid.end()) continue;
                for (const Point& q : cell->second) found = std::min(found, square_gap(p[i], q));
            }
        if (found == best) { put(p[i]); continue; }
        best = found;
        if (best == 0) return 0;
        rebuild(i + 1);
    }
    return best;
}
// [endregion]
