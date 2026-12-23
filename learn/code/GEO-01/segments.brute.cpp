#include <bits/stdc++.h>
using namespace std;
int main() {
    long long ax, ay, bx, by, cx, cy, dx, dy;
    cin >> ax >> ay >> bx >> by >> cx >> cy >> dx >> dy;
    // every lattice point of both small segments, at a resolution fine enough for their crossing points
    auto on = [](long long px, long long py, long long q, long long x1, long long y1, long long x2, long long y2) {
        // is (px/q, py/q) on the segment?
        if ((x2 - x1) * (py - y1 * q) != (y2 - y1) * (px - x1 * q)) return false;
        return min(x1, x2) * q <= px && px <= max(x1, x2) * q && min(y1, y2) * q <= py && py <= max(y1, y2) * q;
    };
    long long den = (bx - ax) * (dy - cy) - (by - ay) * (dx - cx);
    bool hit = false;
    if (den != 0) {
        long long t = (cx - ax) * (dy - cy) - (cy - ay) * (dx - cx);
        long long u = (cx - ax) * (by - ay) - (cy - ay) * (bx - ax);
        if (den < 0) den = -den, t = -t, u = -u;
        hit = t >= 0 && t <= den && u >= 0 && u <= den;
    } else {
        hit = on(ax, ay, 1, cx, cy, dx, dy) || on(bx, by, 1, cx, cy, dx, dy) || on(cx, cy, 1, ax, ay, bx, by) || on(dx, dy, 1, ax, ay, bx, by);
        if (ax == bx && ay == by && !(cx == dx && cy == dy)) hit = on(ax, ay, 1, cx, cy, dx, dy);
        if (cx == dx && cy == dy) hit = on(cx, cy, 1, ax, ay, bx, by) || (ax == bx && ay == by && ax == cx && ay == cy);
    }
    cout << (hit ? "YES" : "NO") << "\n";
}
