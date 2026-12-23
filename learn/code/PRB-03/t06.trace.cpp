#include <cstdio>
#include <random>
int main() {
    std::mt19937 plain, one(1), same(1), two(2);
    std::printf("| Call | `mt19937` default | seed 1 | seed 1 again | seed 2 |\n|---:|---:|---:|---:|---:|\n");
    for (int i = 1; i <= 4; ++i) {
        unsigned a = plain(), b = one(), c = same(), d = two();
        std::printf("| %d | %u | %u | %u | %u |\n", i, a, b, c, d);
    }
    std::mt19937 check;
    check.discard(9999);
    std::printf("\nThe 10000th default output is %u on every conforming compiler.\n", check());
    // rand() % 10000 when rand() covers 0 .. 32767
    int low = 0, high = 0;
    for (int r = 0; r < 32768; ++r) (r % 10000 < 2768 ? low : high) += 1;
    std::printf("\n| Residues of `r %% 10000` | Values of r that give one of them | Each residue appears |\n|---|---:|---|\n");
    std::printf("| 0 to 2767 | %d | %d times |\n| 2768 to 9999 | %d | %d times |\n", low, low / 2768, high, high / (10000 - 2768));
}
