#include "gen.hpp"
int main(int, char** argv) {
    rng.seed(std::atoi(argv[1]));
    int n = length(), m = pick(0, 4) == 0 ? pick(40, 120) : pick(1, 12);
    std::cout << n << ' ' << m << '\n';
    for (int i = 0; i < n; ++i) std::cout << (i ? " " : "") << coeff();
    std::cout << '\n';
    for (int i = 0; i < m; ++i) std::cout << (i ? " " : "") << (i == 0 ? pick(1, 9) : coeff());
    std::cout << '\n';
}
