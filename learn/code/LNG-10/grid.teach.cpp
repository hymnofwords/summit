// Vectors of vectors, teaching version: three ways to turn a table of numbers.
// Input: R and C (1 <= R, C <= 50), then R rows of C integers.
// Output: the transpose (C rows of R), then the grid rotated 90 degrees clockwise (C rows of R),
// then the grid mirrored left to right (R rows of C). A blank line separates the three.
#include <iostream>
#include <vector>

using Grid = std::vector<std::vector<int>>;   // a short name for "a vector of rows"

void printGrid(const Grid& g) {
    for (const auto& row : g) {                       // each row is itself a vector<int>
        for (int c = 0; c < static_cast<int>(row.size()); c++) {
            std::cout << row[c] << (c + 1 < static_cast<int>(row.size()) ? ' ' : '\n');
        }
    }
}

int main() {
    int R, C;
    std::cin >> R >> C;
    // [region make]
    Grid g(R, std::vector<int>(C, 0));   // R rows, and each row is C zeros
    for (int r = 0; r < R; r++) {
        for (int c = 0; c < C; c++) {
            std::cin >> g[r][c];         // g[r] is row r; [c] picks the column inside it
        }
    }
    // [endregion]

    // [region transpose]
    Grid t(C, std::vector<int>(R));      // C rows of R: the shape is swapped
    for (int r = 0; r < R; r++) {
        for (int c = 0; c < C; c++) {
            t[c][r] = g[r][c];           // row r becomes column r
        }
    }
    // [endregion]

    // [region rotate]
    Grid rot(C, std::vector<int>(R));    // rotating also swaps the shape
    for (int r = 0; r < R; r++) {
        for (int c = 0; c < C; c++) {
            rot[c][R - 1 - r] = g[r][c]; // the top row ends up as the rightmost column
        }
    }
    // [endregion]

    // [region mirror]
    Grid m = g;                          // a full copy; g itself stays unchanged
    for (int r = 0; r < R; r++) {
        for (int c = 0; c < C / 2; c++) {            // swap pairs from the outside in, as in reversing
            int other = C - 1 - c;
            int tmp = m[r][c];
            m[r][c] = m[r][other];
            m[r][other] = tmp;
        }
    }
    // [endregion]

    printGrid(t);
    std::cout << '\n';
    printGrid(rot);
    std::cout << '\n';
    printGrid(m);
    return 0;
}
