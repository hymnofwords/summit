// Prints what writing one place past the end of a row did, in a plain -O0 build with no checks.
// This is undefined behaviour: the language promises nothing, and another compiler or flag may differ.
#include <iostream>
int main() {
    int g[2][3] = {{1, 2, 3}, {4, 5, 6}};
    std::cout << "| Moment | g[0][0] | g[0][1] | g[0][2] | g[1][0] | g[1][1] | g[1][2] |\n|---|---:|---:|---:|---:|---:|---:|\n";
    std::cout << "| Before |";
    for (int r = 0; r < 2; r++) for (int c = 0; c < 3; c++) std::cout << ' ' << g[r][c] << " |";
    int c = 3;                 // one past the last column of row 0
    g[0][c] = 99;              // out of range for row 0
    std::cout << "\n| After `g[0][3] = 99` |";
    for (int r = 0; r < 2; r++) for (int cc = 0; cc < 3; cc++) std::cout << ' ' << g[r][cc] << " |";
    std::cout << '\n';
}
