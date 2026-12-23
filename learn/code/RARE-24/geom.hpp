#pragma once
#include <algorithm>
#include <iostream>
#include <vector>

// [region basics]
struct Pt { long long x, y; };
using Polygon = std::vector<Pt>;  // corners in counter-clockwise order

// +1 if a -> b -> c turns left, -1 if right, 0 if the three are in line.
inline int turn(Pt a, Pt b, Pt c) {
    long long v = (b.x - a.x) * (c.y - a.y) - (b.y - a.y) * (c.x - a.x);
    return (v > 0) - (v < 0);
}

// Is p on the closed segment ab?
inline bool on_segment(Pt p, Pt a, Pt b) {
    return turn(a, b, p) == 0 && std::min(a.x, b.x) <= p.x && p.x <= std::max(a.x, b.x) &&
           std::min(a.y, b.y) <= p.y && p.y <= std::max(a.y, b.y);
}

// Is p inside the room or on a wall? p is given in coordinates k times larger.
inline bool contains(const Polygon& P, Pt p, long long k = 1) {
    bool odd = false;
    for (std::size_t i = 0; i < P.size(); ++i) {
        Pt c{k * P[i].x, k * P[i].y};
        Pt d{k * P[(i + 1) % P.size()].x, k * P[(i + 1) % P.size()].y};
        if (on_segment(p, c, d)) return true;
        if ((c.y > p.y) != (d.y > p.y) && (turn(c, d, p) > 0) == (d.y > c.y)) odd = !odd;
    }
    return odd;
}
// [endregion]

// [region visible]
// Does a camera at a see the point b? Both lie in the room. Walls may be touched, never crossed.
inline bool sees(const Polygon& P, Pt a, Pt b) {
    std::vector<Pt> stops{a, b};  // the ends, and every corner lying on the sightline
    for (std::size_t i = 0; i < P.size(); ++i) {
        Pt c = P[i], d = P[(i + 1) % P.size()];
        if (turn(a, b, c) * turn(a, b, d) < 0 && turn(c, d, a) * turn(c, d, b) < 0)
            return false;  // a wall cuts straight through the sightline
        if (on_segment(c, a, b)) stops.push_back(c);
    }
    std::sort(stops.begin(), stops.end(), [&](Pt u, Pt v) {  // order from a towards b
        return (u.x - v.x) * (b.x - a.x) + (u.y - v.y) * (b.y - a.y) < 0;
    });
    for (std::size_t i = 0; i + 1 < stops.size(); ++i) {
        Pt twice_mid{stops[i].x + stops[i + 1].x, stops[i].y + stops[i + 1].y};
        if (!contains(P, twice_mid, 2)) return false;  // this stretch runs outside
    }
    return true;
}
// [endregion]

inline Polygon read_polygon() {
    int n = 0;
    std::cin >> n;
    Polygon P(n);
    for (Pt& p : P) std::cin >> p.x >> p.y;
    return P;
}
