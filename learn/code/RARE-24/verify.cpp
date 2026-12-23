// Checks every promise of guards(): the triangles, the colours, the bound and the coverage.
#include <cstdlib>
#include <iostream>
#include "fisk.hpp"

static void need(bool ok, const char* what) {
    if (!ok) { std::cout << "BAD " << what << '\n'; std::exit(0); }
}

int main() {
    Polygon P = read_polygon();
    int n = (int)P.size();
    std::vector<Ear> cut = triangulate(P);
    need((int)cut.size() == n - 2, "count");
    auto twice = [&](int a, int b, int c) {
        return (P[b].x - P[a].x) * (P[c].y - P[a].y) - (P[b].y - P[a].y) * (P[c].x - P[a].x);
    };
    long long whole = 0, parts = 0;
    for (int i = 1; i + 1 < n; ++i) whole += twice(0, i, i + 1);
    std::vector<int> colour = paint(n, cut), chosen = guards(P);
    for (Ear e : cut) {
        need(twice(e.prev, e.tip, e.next) > 0, "flat triangle");
        parts += twice(e.prev, e.tip, e.next);
        need(sees(P, P[e.prev], P[e.tip]) && sees(P, P[e.tip], P[e.next]) && sees(P, P[e.next], P[e.prev]), "side");
        need(colour[e.prev] + colour[e.tip] + colour[e.next] == 3 && colour[e.prev] != colour[e.tip] &&
             colour[e.tip] != colour[e.next] && colour[e.prev] != colour[e.next], "colours");
        int watched = 0;
        for (int g : chosen) watched += g == e.prev || g == e.tip || g == e.next;
        need(watched == 1, "guard per triangle");
    }
    need(whole == parts, "area");
    need((int)chosen.size() <= n / 3, "bound");
    // Sample the floor directly: every half-step grid point of the room must be seen.
    Polygon Q = P;
    for (Pt& p : Q) p.x *= 2, p.y *= 2;
    Pt low = Q[0], high = Q[0];
    for (Pt p : Q) {
        low = {std::min(low.x, p.x), std::min(low.y, p.y)};
        high = {std::max(high.x, p.x), std::max(high.y, p.y)};
    }
    for (long long x = low.x; x <= high.x; ++x)
        for (long long y = low.y; y <= high.y; ++y) {
            if (!contains(Q, {x, y})) continue;
            bool seen = false;
            for (int g : chosen) seen = seen || sees(Q, Q[g], {x, y});
            need(seen, "dark floor");
        }
    std::cout << "OK\n";
}
