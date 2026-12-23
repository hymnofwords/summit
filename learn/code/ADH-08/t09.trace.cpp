#include <cstdio>
#include "root.hpp"
int main() {
    std::vector<int> p{1, 2, 0, 4, 3, 6, 5}, q;
    square_root(p, q);
    std::printf("| i | 1 | 2 | 3 | 4 | 5 | 6 | 7 |\n|---|---|---|---|---|---|---|---|\n| p(i) |");
    for (int x : p) std::printf(" %d |", x + 1);
    std::printf("\n| q(i) |");
    for (int x : q) std::printf(" %d |", x + 1);
    std::printf("\n| q(q(i)) |");
    for (int i = 0; i < 7; ++i) std::printf(" %d |", q[q[i]] + 1);
    std::printf("\n\nCircles of q:");
    for (auto& ring : circles(q)) {
        std::printf(" (");
        for (std::size_t t = 0; t < ring.size(); ++t) std::printf("%s%d", t ? " " : "", ring[t] + 1);
        std::printf(")");
    }
    std::printf("\n");
}
