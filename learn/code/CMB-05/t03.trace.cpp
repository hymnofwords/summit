#include <cstdio>
#include "walls.hpp"
int main() {
    const int n = 10, s = 0, e = 0, lo = 0, hi = 2;
    Binom choose(n);
    long long width = hi - lo + 2, direct = (n + e - s) / 2, mirror = (n - e - s) / 2 + lo - 1, total = 0;
    std::printf("| Shift k | Copy of the end: up-steps | Added | Mirrored copy: up-steps | Subtracted |\n|---:|---:|---:|---:|---:|\n");
    for (long long k = -2; k <= 2; ++k) {
        long long a = choose(n, direct + k * width), b = choose(n, mirror + k * width);
        total += a - b;
        std::printf("| %lld | %lld | %lld | %lld | %lld |\n", k, direct + k * width, a, mirror + k * width, b);
    }
    std::printf("\nAdded minus subtracted = %lld. The function returns %lld.\n", total, walks_between(choose, n, s, e, lo, hi));
}
