// Random large tests for "Playlist shuffles": n up to 10^6, a few queries (the second check is O(n) each).
#include <cstdio>
#include <cstdlib>
#include <random>

int main(int, char** argv) {
    std::mt19937 rng(std::atoi(argv[1]));
    auto pick = [&](int lo, int hi) { return std::uniform_int_distribution<int>(lo, hi)(rng); };
    int t = pick(1, 3);
    std::printf("%d\n", t);
    for (int i = 0; i < t; i++) {
        int n = pick(1, 1000000), k;
        int mode = pick(0, 2);
        if (mode == 0) k = pick(0, n);
        else if (mode == 1) k = pick(0, n / 2 + 1 < n ? n / 2 + 1 : n);
        else k = (n + 1) / 2;
        std::printf("%d %d\n", n, k);
    }
    return 0;
}
