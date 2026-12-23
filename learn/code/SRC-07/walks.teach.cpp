// Exact-length walks, teaching version.
// Input: h, w and L (2 <= h, w <= 6, 1 <= L <= 20), then h lines of w characters: '.' open, '#' wall, 'S' start, 'T' target (one each).
// Output: the number of paths from S to T with exactly L moves (up, down, left or right) that never visit a cell twice.
#include <cstdlib>
#include <iostream>
#include <string>

// [region solve]
typedef long long ll;
int h, w, L, targetR, targetC;
std::string grid[6];
bool seen[6][6];
const int DR[4] = {-1, 1, 0, 0}, DC[4] = {0, 0, -1, 1};

ll walk(int r, int c, int steps) {
    if (r == targetR && c == targetC) return steps == L;      // the path ends the first time it reaches T: it cannot come back
    int remaining = L - steps;
    int dist = std::abs(r - targetR) + std::abs(c - targetC);
    if (dist > remaining) return 0;                           // pruning: not enough moves left to reach T
    ll total = 0;
    for (int d = 0; d < 4; ++d) {
        int nr = r + DR[d], nc = c + DC[d];
        if (nr < 0 || nr >= h || nc < 0 || nc >= w || grid[nr][nc] == '#' || seen[nr][nc]) continue;
        seen[nr][nc] = true;
        total += walk(nr, nc, steps + 1);
        seen[nr][nc] = false;
    }
    return total;
}
// [endregion]

int main() {
    std::cin >> h >> w >> L;
    int sr = 0, sc = 0;
    for (int r = 0; r < h; ++r) {
        std::cin >> grid[r];
        for (int c = 0; c < w; ++c) {
            if (grid[r][c] == 'S') { sr = r; sc = c; }
            if (grid[r][c] == 'T') { targetR = r; targetC = c; }
        }
    }
    seen[sr][sc] = true;
    // Parity: every move changes r + c by one, so a walk of L moves from S can end on T only if L and the distance
    // from S to T are both even or both odd. The difference never changes along a walk, so one check at the start is enough.
    int start = std::abs(sr - targetR) + std::abs(sc - targetC);
    if ((L - start) % 2 != 0) { std::cout << 0 << "\n"; return 0; }
    std::cout << walk(sr, sc, 0) << "\n";
}
