#include "gen.hpp"
int main(int, char** argv) {
    rng.seed(std::atoi(argv[1]));
    int k = pick(0, 19) == 0 ? pick(34, 45) : pick(1, 8);
    unsigned long long n = pick(0, 1) ? pick(0, 60) : 1000000000000000000ULL - pick(0, 100);
    std::cout << k << ' ' << n << '\n';
    for (int t = 0; t < 2; ++t) {
        for (int i = 0; i < k; ++i) std::cout << coeff() << ' ';
        std::cout << '\n';
    }
}
