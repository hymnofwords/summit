#include <cstdio>
#include "board.hpp"
int main() {
    const int n = 4;
    std::printf("| Cell added (guest, chair) | r0 | r1 | r2 | r3 | r4 |\n|---|---:|---:|---:|---:|---:|\n");
    long long idle[5] = {1, 0, 0, 0, 0}, took[5] = {0, 0, 0, 0, 0};
    for (int cell = 0; cell < 2 * n - 1; ++cell) {
        for (int j = n; j >= 0; --j) {
            long long pick = j > 0 ? idle[j - 1] : 0;
            idle[j] += took[j];
            took[j] = pick;
        }
        std::printf("| (%d, %d) |", cell / 2, (cell + 1) / 2);
        for (int j = 0; j <= n; ++j) std::printf(" %lld |", idle[j] + took[j]);
        std::printf("\n");
    }
    long long fact[5] = {1, 1, 2, 6, 24}, sum = 0;
    std::printf("\n| Refusals picked j | r_j | Ways to seat the rest (4-j)! | Signed term | Running total |\n|---:|---:|---:|---:|---:|\n");
    for (int j = 0; j <= n; ++j) {
        long long term = (idle[j] + took[j]) * fact[n - j] * (j % 2 ? -1 : 1);
        sum += term;
        std::printf("| %d | %lld | %lld | %+lld | %lld |\n", j, idle[j] + took[j], fact[n - j], term, sum);
    }
    std::vector<int> all(n, 1);
    std::printf("\nThe function returns %lld seatings with nobody on a refused chair.\n", seatings(n, all, all)[0]);
}
