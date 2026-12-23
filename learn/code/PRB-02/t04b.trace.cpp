#include <cstdio>
#include <initializer_list>
#include "streak.hpp"
int main() {
    std::printf("| Heads in a row s | a | b | c = 1 - b |\n|---:|---:|---:|---:|\n");
    double a = 0, c = 1, p = 0.5;
    std::printf("| 3 (done) | 0 | 0 | 1 |\n");
    for (int s = 2; s >= 0; --s) {
        a = 1 + p * a;
        c = p * c;
        std::printf("| %d | %g | %g | %g |\n", s, a, 1 - c, c);
    }
    std::printf("\nSo E[0] = a / c = %g. The function returns %g for k = 3.\n", a / c, flips_for_streak(3, 0.5));
    std::printf("\n| k | 1 | 2 | 3 | 4 | 10 | 20 |\n|---|---:|---:|---:|---:|---:|---:|\n| Expected flips |");
    for (int k : {1, 2, 3, 4, 10, 20}) std::printf(" %.0f |", flips_for_streak(k, 0.5));
    std::printf("\n");
}
