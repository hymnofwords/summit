// Test-only: lattice drawings, and the same regions found by joining half cells.
#pragma once
#include <deque>
#include <numeric>
#include "faces.hpp"

struct HalfCells {
    // Every unit cell is cut into two triangles; area 1/2 each, so twice the area = how many.
    std::vector<std::vector<std::pair<int, int>>> next;  // {triangle, 1 if a wall is crossed}
    int outside = 0;

    explicit HalfCells(const Drawing& d) {
        long long W = 0, H = 0;
        for (Point p : d.at) W = std::max(W, p.x), H = std::max(H, p.y);
        auto has = [&](long long x1, long long y1, long long x2, long long y2) {
            for (auto [u, v] : d.edges) {
                Point a = d.at[u], b = d.at[v];
                if ((a.x == x1 && a.y == y1 && b.x == x2 && b.y == y2) || (b.x == x1 && b.y == y1 && a.x == x2 && a.y == y2))
                    return 1;
            }
            return 0;
        };
        outside = int(2 * W * H);
        next.assign(outside + 1, {});
        auto join = [&](int a, int b, int wall) {
            next[a].push_back({b, wall});
            next[b].push_back({a, wall});
        };
        // side: 0 bottom, 1 right, 2 top, 3 left
        auto half = [&](long long x, long long y, int side) {
            int base = int(2 * (y * W + x));
            if (has(x + 1, y, x, y + 1)) return base + (side == 0 || side == 3 ? 0 : 1);
            return base + (side == 0 || side == 1 ? 0 : 1);
        };
        for (long long y = 0; y < H; ++y)
            for (long long x = 0; x < W; ++x) {
                int diagonal = has(x, y, x + 1, y + 1) | has(x + 1, y, x, y + 1);
                join(int(2 * (y * W + x)), int(2 * (y * W + x) + 1), diagonal);
                if (x + 1 < W) join(half(x, y, 1), half(x + 1, y, 3), has(x + 1, y, x + 1, y + 1));
                if (y + 1 < H) join(half(x, y, 2), half(x, y + 1, 0), has(x, y + 1, x + 1, y + 1));
                if (x == 0) join(half(x, y, 3), outside, has(x, y, x, y + 1));
                if (x == W - 1) join(half(x, y, 1), outside, has(W, y, W, y + 1));
                if (y == 0) join(half(x, y, 0), outside, has(x, y, x + 1, y));
                if (y == H - 1) join(half(x, y, 2), outside, has(x, H, x + 1, H));
            }
    }

    // bounded regions as {twice area, fewest walls to the outside}
    std::vector<std::pair<long long, int>> regions() const {
        int n = int(next.size());
        std::vector<int> walls(n, 1 << 20);
        std::deque<int> todo{outside};
        walls[outside] = 0;
        while (!todo.empty()) {
            int a = todo.front();
            todo.pop_front();
            for (auto [b, w] : next[a])
                if (walls[a] + w < walls[b]) {
                    walls[b] = walls[a] + w;
                    if (w) todo.push_back(b);
                    else todo.push_front(b);
                }
        }
        std::vector<int> seen(n, 0);
        std::vector<std::pair<long long, int>> result;
        for (int s = 0; s < n; ++s) {
            if (seen[s]) continue;
            std::vector<int> part{s};
            seen[s] = 1;
            bool open = false;
            for (int i = 0; i < int(part.size()); ++i) {
                if (part[i] == outside) open = true;
                for (auto [b, w] : next[part[i]])
                    if (!w && !seen[b]) seen[b] = 1, part.push_back(b);
            }
            if (!open) result.push_back({(long long)part.size(), walls[s]});
        }
        std::sort(result.begin(), result.end());
        return result;
    }
};
