#include "gen.hpp"
int main(int, char** argv) {
    rng.seed(std::atoi(argv[1]));
    int n = length();
    std::cout << n << ' ' << coeff() << '\n';
    for (int i = 0; i < n; ++i) std::cout << coeff() << ' ';
    std::cout << '\n';
}
