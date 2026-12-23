#include "gen.hpp"
int main(int, char** argv) {
    rng.seed(std::atoi(argv[1]));
    int m = length(), n = length();
    std::cout << m << ' ' << n << '\n' << pick(1, 998244352);
    for (int i = 1; i < m; ++i) std::cout << ' ' << coeff();
    std::cout << '\n';
}
