// Random simple polygons on a small grid, so that corners in line are common.
#include <algorithm>
#include <cmath>
#include <iostream>
#include <random>
#include <string>
#include "geom.hpp"

static bool touch(Pt a, Pt b, Pt c, Pt d) {
    if (turn(a, b, c) * turn(a, b, d) < 0 && turn(c, d, a) * turn(c, d, b) < 0) return true;
    return on_segment(c, a, b) || on_segment(d, a, b) || on_segment(a, c, d) || on_segment(b, c, d);
}

static bool simple(const Polygon& P) {
    int n = (int)P.size();
    for (int i = 0; i < n; ++i) {
        Pt a = P[i], b = P[(i + 1) % n], c = P[(i + 2) % n];
        if (on_segment(c, a, b) || on_segment(a, b, c)) return false;  // walls folding back
        for (int j = i + 2; j < n; ++j)
            if (!(i == 0 && j == n - 1) && touch(a, b, P[j], P[(j + 1) % n])) return false;
    }
    return true;
}

int main(int, char** argv) {
    std::mt19937 rng((unsigned)std::stoull(argv[1]));
    while (true) {
        int n = 3 + (int)(rng() % 10), size = 3 + (int)(rng() % 8);
        Polygon P(n);
        for (Pt& p : P) p = {(long long)(rng() % (size + 1)), (long long)(rng() % (size + 1))};
        double cx = 0, cy = 0;
        for (Pt p : P) cx += (double)p.x / n, cy += (double)p.y / n;
        std::sort(P.begin(), P.end(), [&](Pt a, Pt b) {
            return std::atan2((double)a.y - cy, (double)a.x - cx) < std::atan2((double)b.y - cy, (double)b.x - cx);
        });
        if (rng() % 2) {  // untangle a shuffled order instead, for twistier rooms
            std::shuffle(P.begin(), P.end(), rng);
            for (int tries = 0; tries < 100 && !simple(P); ++tries) {
                int i = (int)(rng() % n), j = (int)(rng() % n);
                if (i > j) std::swap(i, j);
                Polygon Q = P;
                std::reverse(Q.begin() + i, Q.begin() + j + 1);
                if (simple(Q) || rng() % 3 == 0) P = Q;
            }
        }
        long long area = 0;
        for (int i = 0; i < n; ++i) area += P[i].x * P[(i + 1) % n].y - P[i].y * P[(i + 1) % n].x;
        if (area == 0 || !simple(P)) continue;
        if (area < 0) std::reverse(P.begin(), P.end());
        std::cout << n << '\n';
        for (Pt p : P) std::cout << p.x << ' ' << p.y << '\n';
        return 0;
    }
}
