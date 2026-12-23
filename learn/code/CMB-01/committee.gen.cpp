// Random small tests for "Committee with a rule".
#include <cstdio>
#include <cstdlib>
#include <random>

int main(int, char** argv) {
    std::mt19937 rng(std::atoi(argv[1]));
    auto pick = [&](int lo, int hi) { return std::uniform_int_distribution<int>(lo, hi)(rng); };
    int t = pick(1, 4);
    std::printf("%d\n", t);
    for (int i = 0; i < t; i++) {
        int s = pick(0, 8), j = pick(0, 16 - s);
        std::printf("%d %d %d\n", s, j, pick(1, 17));
    }
    return 0;
}
