// Largest free square, teaching version.
// Input: h and w, then h rows of w characters: '.' is free ground and '#' is rock. Output the side length of the
// largest square made only of free ground (0 if there is no free cell).
#include <algorithm>
#include <iostream>
#include <string>
#include <vector>
using namespace std;
// [region solve]
int largestSquare(const vector<string>& grid) {
    int h = (int)grid.size(), w = (int)grid[0].size();
    // side[r][c] = side of the largest free square whose bottom-right corner is cell (r, c)
    vector<vector<int>> side(h, vector<int>(w, 0));
    int best = 0;
    for (int r = 0; r < h; ++r)
        for (int c = 0; c < w; ++c) {
            if (grid[r][c] == '#') continue;
            if (r == 0 || c == 0) side[r][c] = 1;
            else side[r][c] = 1 + min({side[r - 1][c], side[r][c - 1], side[r - 1][c - 1]});
            best = max(best, side[r][c]);
        }
    return best;
}
// [endregion]

int main() {
    int h, w;
    cin >> h >> w;
    vector<string> grid(h);
    for (auto& row : grid) cin >> row;
    cout << largestSquare(grid) << "\n";
}
