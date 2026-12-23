#pragma once
#include <vector>
#include "geom.hpp"

#ifndef ON_EAR
#define ON_EAR(ear)
#endif

struct Ear { int prev, tip, next; };  // one triangle, remembered in the order it was cut off

// [region triangulate]
// Can corner v be cut off, along the line joining its two current neighbours?
inline bool is_ear(const Polygon& P, const std::vector<int>& before, const std::vector<int>& after, int v) {
    int a = before[v], c = after[v];
    if (turn(P[a], P[v], P[c]) <= 0) return false;  // the corner must bulge outwards
    for (int w = after[c]; w != a; w = after[w])    // no other corner inside or on the triangle
        if (turn(P[a], P[v], P[w]) >= 0 && turn(P[v], P[c], P[w]) >= 0 && turn(P[c], P[a], P[w]) >= 0)
            return false;
    return true;
}

// Cuts a simple counter-clockwise polygon into n - 2 triangles. O(n^2).
inline std::vector<Ear> triangulate(const Polygon& P) {
    int n = (int)P.size();
    std::vector<int> before(n), after(n);
    for (int i = 0; i < n; ++i) before[i] = (i + n - 1) % n, after[i] = (i + 1) % n;
    std::vector<char> ear(n);
    for (int i = 0; i < n; ++i) ear[i] = is_ear(P, before, after, i);
    std::vector<Ear> cut;
    int v = 0;
    for (int corners = n; corners > 3; --corners) {
        while (!ear[v]) v = after[v];
        int a = before[v], c = after[v];
        cut.push_back({a, v, c});
        ON_EAR(cut.back());
        after[a] = c, before[c] = a;  // the corner v is gone
        ear[a] = is_ear(P, before, after, a);  // only the two neighbours can change
        ear[c] = is_ear(P, before, after, c);
        v = c;
    }
    cut.push_back({before[v], v, after[v]});
    ON_EAR(cut.back());
    return cut;
}
// [endregion]

// [region colour]
// Paints the corners 0, 1, 2 so that every triangle shows all three.
inline std::vector<int> paint(int n, const std::vector<Ear>& cut) {
    std::vector<int> colour(n, -1);
    Ear last = cut.back();
    colour[last.prev] = 0, colour[last.tip] = 1, colour[last.next] = 2;
    for (int i = (int)cut.size() - 2; i >= 0; --i)  // glue the triangles back, newest first
        colour[cut[i].tip] = 3 - colour[cut[i].prev] - colour[cut[i].next];
    return colour;
}

// At most n / 3 corners whose cameras together see the whole room.
inline std::vector<int> guards(const Polygon& P) {
    int n = (int)P.size();
    std::vector<int> colour = paint(n, triangulate(P));
    std::vector<int> group[3];
    for (int i = 0; i < n; ++i) group[colour[i]].push_back(i);
    int best = 0;
    for (int c = 1; c < 3; ++c)
        if (group[c].size() < group[best].size()) best = c;
    return group[best];
}
// [endregion]
