#include <cstdio>
#include "additive.hpp"
int main() {
    std::vector<Known> known{{0, 0, 7}, {0, 2, 4}, {1, 2, 9}, {2, 0, 2}};
    std::vector<long long> a, b;
    bool ok = complete(3, 3, known, a, b);
    std::printf("`complete` returns %s with a = %lld, %lld, %lld and b = %lld, %lld, %lld.\n\n", ok ? "true" : "false",
                a[0], a[1], a[2], b[0], b[1], b[2]);
    std::printf("| a[i] + b[j] | b = %lld | b = %lld | b = %lld |\n|---|---:|---:|---:|\n", b[0], b[1], b[2]);
    for (int i = 0; i < 3; ++i) {
        std::printf("| a = %lld |", a[i]);
        for (int j = 0; j < 3; ++j) {
            bool given = false;
            for (auto& k : known) given |= k.r == i && k.c == j;
            std::printf(given ? " **%lld** |" : " %lld |", a[i] + b[j]);
        }
        std::printf("\n");
    }
    known.push_back({2, 2, 5});
    std::printf("\nAdding a fifth clue, row 3 column 3 = 5, makes it return %s.\n", complete(3, 3, known, a, b) ? "true" : "false");
}
