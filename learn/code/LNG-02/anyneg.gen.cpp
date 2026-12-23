// Generator for "Any negative?": a few test cases, small n, values mostly positive.
#include <cstdio>
#include <cstdlib>
#include <random>
int main(int, char** argv) {
    std::mt19937 rng(std::atoi(argv[1]));
    int t = rng() % 6 + 1;
    std::printf("%d\n", t);
    for (int c = 0; c < t; c++) {
        int n = rng() % 8 + 1;
        int chance = rng() % 4;  // 0: no negatives at all
        std::printf("%d\n", n);
        for (int i = 0; i < n; i++) {
            int x = (int)(rng() % 2000000001) - 1000000000;
            if (chance == 0 || rng() % 3) x = x < 0 ? -x : x;
            std::printf("%d%c", x, i + 1 < n ? ' ' : '\n');
        }
    }
}
