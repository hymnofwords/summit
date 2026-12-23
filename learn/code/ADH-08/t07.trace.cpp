#include <cstdio>
#include "tromino.hpp"
int main() {
    int n = 5;
    std::vector<Piece> out;
    cover(n, 2, 2, out);
    std::vector<char> at(n * n, '.');
    char label = 'A';
    for (auto p : out) {
        for (int k = 0; k < 3; ++k) at[(p.r + (p.across ? 0 : k)) * n + p.c + (p.across ? k : 0)] = label;
        ++label;
    }
    std::printf("| Row \\ column | 0 | 1 | 2 | 3 | 4 |\n|---|---|---|---|---|---|\n");
    for (int r = 0; r < n; ++r) {
        std::printf("| %d |", r);
        for (int c = 0; c < n; ++c) std::printf(" %c |", r == 2 && c == 2 ? '#' : at[r * n + c]);
        std::printf("\n");
    }
    std::printf("\n%zu pieces. The hole is marked #.\n", out.size());
}
