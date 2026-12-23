#include <cstdio>
#include "bell.hpp"
int main() {
    std::printf("| Row n | Bell triangle row | B(n) |\n|---:|---|---:|\n");
    std::vector<long long> row{1};
    std::printf("| 0 | 1 | 1 |\n");
    for (int n = 1; n <= 5; ++n) {
        std::vector<long long> next{row.back()};
        for (long long above : row) next.push_back(next.back() + above);
        row = next;
        std::printf("| %d |", n);
        for (long long v : row) std::printf(" %lld", v);
        std::printf(" | %lld |\n", row.front());
    }
    std::printf("\n| Index | Labels of items 0..3 |\n|---:|---|\n");
    for (long long i = 0; i < 15; ++i) {
        std::printf("| %lld | ", i);
        for (int g : grouping(4, i)) std::printf("%d", g);
        std::printf(" |\n");
    }
}
