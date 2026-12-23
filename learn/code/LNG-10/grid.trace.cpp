// Prints the trace table for LNG-10.05: where each cell of a 2 x 3 grid goes when rotated clockwise.
#include <iostream>
int main() {
    const int R = 2, C = 3;
    int g[R][C] = {{1, 2, 3}, {4, 5, 6}};
    int rot[C][R] = {};
    std::cout << "| Cell (r, c) | Value | Goes to (c, R − 1 − r) |\n|:---:|---:|:---:|\n";
    for (int r = 0; r < R; r++)
        for (int c = 0; c < C; c++) {
            rot[c][R - 1 - r] = g[r][c];
            std::cout << "| (" << r << ", " << c << ") | " << g[r][c] << " | (" << c << ", " << R - 1 - r << ") |\n";
        }
    std::cout << "\nRotated grid, " << C << " rows of " << R << ":\n\n";
    std::cout << "| | column 0 | column 1 |\n|---|---:|---:|\n";
    for (int r = 0; r < C; r++) std::cout << "| row " << r << " | " << rot[r][0] << " | " << rot[r][1] << " |\n";
}
