// Random library: 1 to 8 books; days near each other or far apart (up to 10^9).
#include <cstdio>
#include <cstdlib>
#include <random>
int main(int, char** argv) {
    std::mt19937 rng(std::strtoul(argv[1], nullptr, 10));
    int n = 1 + (int)(rng() % 8);
    std::printf("%d\n", n);
    for (int i = 0; i < n; i++) {
        long long d, r;
        if (rng() % 4 == 0) { d = 1 + rng() % 1000000000; r = 1 + rng() % 1000000000; }
        else { d = 1 + rng() % 40; r = 1 + rng() % 40; }
        if (rng() % 10 == 0) { d = 1; r = 1000000000; }
        std::printf("%lld %lld\n", d, r);
    }
}
