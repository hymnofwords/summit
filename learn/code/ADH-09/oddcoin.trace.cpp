#include <bits/stdc++.h>
using namespace std;
struct Pan { int u, h, l, g; };                              // how many of each kind go on one pan

// u: could be heavy or light. h: can only be heavy. l: can only be light. g: known good.
struct Planner {
    map<array<int, 5>, pair<bool, pair<Pan, Pan>>> memo;
    // Can w weighings always settle this state? If so, `memo` remembers which pans to use first.
    bool solve(int u, int h, int l, int g, int w) {
        if (2 * u + h + l <= 1) return true;                 // at most one explanation left
        int reach = 1;
        for (int i = 0; i < w; ++i) reach *= 3;
        if (2 * u + h + l > reach || w == 0) return false;   // the information bound prunes
        array<int, 5> key{u, h, l, g, w};
        if (memo.count(key)) return memo[key].first;
        memo[key] = {false, {}};
        for (int a = 0; a <= u; ++a)
        for (int b = 0; b <= h; ++b)
        for (int c = 0; c <= l; ++c)
        for (int d = 0; d <= g; ++d) {
            int size = a + b + c + d;                        // left pan: a, b, c, d coins of the four kinds
            if (size == 0) continue;
            for (int e = 0; e <= u - a; ++e)
            for (int f = 0; f <= h - b; ++f)
            for (int i = 0; i <= l - c; ++i) {
                int j = size - e - f - i;                    // good coins fill the right pan
                if (j < 0 || j > g - d) continue;
                int off = u - a - e, offH = h - b - f, offL = l - c - i, all = u + h + l + g;
                // left heavier: left suspects can be heavy, right suspects can be light
                if (!solve(0, a + b, e + i, all - (a + b + e + i), w - 1)) continue;
                if (!solve(0, e + f, a + c, all - (e + f + a + c), w - 1)) continue;
                if (!solve(off, offH, offL, all - off - offH - offL, w - 1)) continue;
                memo[key] = {true, {Pan{a, b, c, d}, Pan{e, f, i, j}}};
                return true;
            }
        }
        return false;
    }
};

int main() {
    printf("### The most coins that w weighings can handle (planner search against the bound)\n\n");
    printf("| weighings w | planner handles up to n = | (3^w - 3) / 2 |\n|---:|---:|---:|\n");
    int p3 = 3;
    for (int w = 2; w <= 4; ++w) {
        p3 *= 3;
        int best = 0;
        for (int n = 3; n <= 45; ++n) { Planner pl; if (pl.solve(n, 0, 0, 0, w)) best = n; else break; }
        printf("| %d | %d | %d |\n", w, best, (p3 - 3) / 2);
    }
    printf("\n### The first weighing for 12 coins\n\n");
    Planner pl;
    pl.solve(12, 0, 0, 0, 3);
    auto [a, b] = pl.memo[{12, 0, 0, 0, 3}].second;
    printf("Left pan: %d unknown coins. Right pan: %d unknown coins. Off the scale: %d.\n", a.u, b.u, 12 - a.u - b.u);
}
