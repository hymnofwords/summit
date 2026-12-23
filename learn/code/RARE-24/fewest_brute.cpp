// Every subset of corners, with its own sight test: cut the sightline wherever it meets a wall,
// then ask whether the middle of each piece is in the room. All arithmetic is exact.
#include <algorithm>
#include <iostream>
#include <utility>
#include <vector>
#include "geom.hpp"

using Big = __int128;

static bool inside(const Polygon& P, Big px, Big py, Big D) {  // the point (px / D, py / D)
    bool odd = false;
    for (std::size_t i = 0; i < P.size(); ++i) {
        Pt c = P[i], d = P[(i + 1) % P.size()];
        Big cx = c.x * D, cy = c.y * D, dx = d.x * D, dy = d.y * D;
        Big side = (d.x - c.x) * (py - cy) - (d.y - c.y) * (px - cx);
        if (side == 0 && px >= std::min(cx, dx) && px <= std::max(cx, dx) && py >= std::min(cy, dy) && py <= std::max(cy, dy))
            return true;
        if ((cy > py) != (dy > py) && (side > 0) == (dy > cy)) odd = !odd;
    }
    return odd;
}

static bool watches(const Polygon& P, Pt a, Pt b) {
    long long rx = b.x - a.x, ry = b.y - a.y, len = rx * rx + ry * ry;
    if (len == 0) return true;
    std::vector<std::pair<long long, long long>> cuts{{0, 1}, {1, 1}};  // t = first / second
    for (std::size_t i = 0; i < P.size(); ++i) {
        Pt c = P[i], d = P[(i + 1) % P.size()];
        long long sx = d.x - c.x, sy = d.y - c.y, qx = c.x - a.x, qy = c.y - a.y;
        long long D = rx * sy - ry * sx, t = qx * sy - qy * sx, u = qx * ry - qy * rx;
        if (D != 0) {
            if (D < 0) D = -D, t = -t, u = -u;
            if (t >= 0 && t <= D && u >= 0 && u <= D) cuts.push_back({t, D});
        } else if (u == 0) {
            for (Pt p : {c, d}) {
                long long k = (p.x - a.x) * rx + (p.y - a.y) * ry;
                if (k >= 0 && k <= len) cuts.push_back({k, len});
            }
        }
    }
    std::sort(cuts.begin(), cuts.end(), [](auto x, auto y) { return x.first * y.second < y.first * x.second; });
    for (std::size_t i = 0; i + 1 < cuts.size(); ++i) {
        auto [n1, d1] = cuts[i];
        auto [n2, d2] = cuts[i + 1];
        Big D = (Big)2 * d1 * d2, t = (Big)n1 * d2 + (Big)n2 * d1;
        if (!inside(P, a.x * D + rx * t, a.y * D + ry * t, D)) return false;
    }
    return true;
}

int main() {
    Polygon P = read_polygon();
    int n = (int)P.size(), best = n;
    std::vector<int> view(n, 0);
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < n; ++j)
            if (watches(P, P[i], P[j])) view[i] |= 1 << j;
    for (int set = 1; set < (1 << n); ++set) {
        int seen = 0, size = 0;
        for (int i = 0; i < n; ++i)
            if (set >> i & 1) seen |= view[i], ++size;
        if (seen == (1 << n) - 1) best = std::min(best, size);
    }
    std::cout << best << '\n';
}
