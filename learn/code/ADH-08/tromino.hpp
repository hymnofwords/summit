#pragma once
#include <vector>

// An n x n board with one cell (r, c) removed, both from 0. Cover the rest with
// straight 1 x 3 pieces. A piece is recorded by its first cell and its direction.
struct Piece { int r, c; bool across; };
// [region rule]
bool hole_allowed(int n, int r, int c) {
    if (n % 3 == 0) return false;            // the free cells do not come in threes
    int want = (n - 1) % 3;                  // 0 when n = 3k+1, 1 when n = 3k+2
    if (want == 1) want = 2;
    return r % 3 == want && c % 3 == want;
}
// [endregion]

// [region build]
// Fill the rectangle of rows [r0, r1) and columns [c0, c1); one side is a multiple of 3.
void fill_rectangle(int r0, int r1, int c0, int c1, std::vector<Piece>& out) {
    if ((c1 - c0) % 3 == 0) {
        for (int r = r0; r < r1; ++r)
            for (int c = c0; c < c1; c += 3) out.push_back({r, c, true});
    } else {
        for (int c = c0; c < c1; ++c)
            for (int r = r0; r < r1; r += 3) out.push_back({r, c, false});
    }
}

bool cover(int n, int r, int c, std::vector<Piece>& out) {
    out.clear();
    if (!hole_allowed(n, r, c)) return false;
    fill_rectangle(0, r, 0, c + 1, out);        // above the hole, and left of it
    fill_rectangle(0, r + 1, c + 1, n, out);    // to the right, down to the hole's row
    fill_rectangle(r + 1, n, c, n, out);        // below, from the hole's column
    fill_rectangle(r, n, 0, c, out);            // to the left, from the hole's row
    return true;
}
// [endregion]
