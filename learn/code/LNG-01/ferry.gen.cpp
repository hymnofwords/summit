// Generator for the ferry queue: small queues, so a car that does not fit often comes before one that does.
#include <cstdio>
#include <cstdlib>
#include <random>
int main(int, char** argv) {
    std::mt19937 rng(std::atoi(argv[1]));
    int n = rng() % 7 + 1, room = rng() % 30 + 1;
    std::printf("%d %d\n", n, room);
    for (int i = 0; i < n; i++) std::printf("%d%c", (int)(rng() % 12 + 1), i + 1 < n ? ' ' : '\n');
}
