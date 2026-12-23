#pragma once
#include "geom.hpp"

// [region kernel]
struct Frac { long long num, den; };  // den > 0, or 0 for plus or minus infinity
inline bool less_than(Frac a, Frac b) { return (__int128)a.num * b.den < (__int128)b.num * a.den; }

// Is there a point from which one camera sees the whole room? Exact, O(n^2).
inline bool one_camera(const Polygon& P) {
    std::size_t n = P.size();
    auto wall = [&](std::size_t i) { return Pt{P[(i + 1) % n].x - P[i].x, P[(i + 1) % n].y - P[i].y}; };
    for (std::size_t i = 0; i < n; ++i) {  // search along the line of wall i
        Pt a = P[i], d = wall(i);
        Frac low{-1, 0}, high{1, 0};       // allowed t in a + t * d
        bool open = true;
        for (std::size_t j = 0; j < n; ++j) {
            Pt e = wall(j);
            // inner side of wall j: A + t * B >= 0
            long long A = e.x * (a.y - P[j].y) - e.y * (a.x - P[j].x);
            long long B = e.x * d.y - e.y * d.x;
            if (B == 0) open = open && A >= 0;
            else if (B > 0 && less_than(low, {-A, B})) low = {-A, B};
            else if (B < 0 && less_than({A, -B}, high)) high = {A, -B};
        }
        if (open && !less_than(high, low)) return true;
    }
    return false;
}
// [endregion]
