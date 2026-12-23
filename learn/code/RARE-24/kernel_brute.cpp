// A second method: if any good point exists, some crossing of two wall lines is good.
#include <iostream>
#include "geom.hpp"

int main() {
    Polygon P = read_polygon();
    std::size_t n = P.size();
    for (std::size_t i = 0; i < n; ++i)
        for (std::size_t j = i + 1; j < n; ++j) {
            Pt a = P[i], b = P[(i + 1) % n], c = P[j], d = P[(j + 1) % n];
            long long rx = b.x - a.x, ry = b.y - a.y, sx = d.x - c.x, sy = d.y - c.y;
            long long D = rx * sy - ry * sx;
            if (D == 0) continue;
            long long t = (c.x - a.x) * sy - (c.y - a.y) * sx;
            __int128 X = (__int128)a.x * D + (__int128)rx * t, Y = (__int128)a.y * D + (__int128)ry * t;
            if (D < 0) X = -X, Y = -Y, D = -D;
            bool good = true;
            for (std::size_t k = 0; k < n; ++k) {
                Pt u = P[k], v = P[(k + 1) % n];
                good = good && (v.x - u.x) * (Y - (__int128)u.y * D) - (v.y - u.y) * (X - (__int128)u.x * D) >= 0;
            }
            if (good) { std::cout << "YES\n"; return 0; }
        }
    std::cout << "NO\n";
}
