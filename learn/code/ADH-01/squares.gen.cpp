// Random tests for "Squares hiding in a grid": n from 1 to 300.
#include <cstdio>
#include <cstdlib>
#include <random>

int main(int, char** argv) {
    std::mt19937 rng(std::atoi(argv[1]));
    std::printf("%d\n", std::uniform_int_distribution<int>(1, 300)(rng));
    return 0;
}
