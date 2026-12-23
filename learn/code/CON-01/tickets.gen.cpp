// Random group: 1 to 100 people, ages 0 to 120, with extra weight on the borders 11, 12, 64, 65.
#include <cstdio>
#include <cstdlib>
#include <random>
int main(int, char** argv) {
    std::mt19937 rng(std::strtoul(argv[1], nullptr, 10));
    int n = 1 + (int)(rng() % 100);
    const int borders[] = {0, 11, 12, 64, 65, 120};
    std::printf("%d\n", n);
    for (int i = 0; i < n; i++) {
        int age = (rng() % 3 == 0) ? borders[rng() % 6] : (int)(rng() % 121);
        std::printf("%d%c", age, i + 1 < n ? ' ' : '\n');
    }
}
