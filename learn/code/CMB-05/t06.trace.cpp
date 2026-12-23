#include <cstdio>
#include "stirling.hpp"
int main() {
    Stirling s(5);
    for (int kind = 0; kind < 2; ++kind) {
        std::printf("%s\n\n| n | k=0 | k=1 | k=2 | k=3 | k=4 | k=5 | Row total |\n|---:|---:|---:|---:|---:|---:|---:|---:|\n",
                    kind ? "**Cycles c(n, k)**" : "**Groups S(n, k)**");
        for (int n = 0; n <= 5; ++n) {
            long long total = 0;
            std::printf("| %d |", n);
            for (int k = 0; k <= 5; ++k) {
                long long v = kind ? s.loop[n][k] : s.set[n][k];
                total += v;
                std::printf(" %lld |", v);
            }
            std::printf(" %lld |\n", total);
        }
        std::printf("\n");
    }
}
