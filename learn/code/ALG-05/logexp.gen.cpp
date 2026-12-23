#include "gen.hpp"
int main(int, char** argv) {
    rng.seed(std::atoi(argv[1]));
    bool isLog = pick(0, 1);
    int m = length(), n = length();
    std::cout << (isLog ? "log " : "exp ") << m << ' ' << n << '\n' << (isLog ? 1 : 0);
    for (int i = 1; i < m; ++i) std::cout << ' ' << coeff();
    std::cout << '\n';
}
