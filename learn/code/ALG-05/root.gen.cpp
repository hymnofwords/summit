#include "gen.hpp"
int main(int, char** argv) {
    rng.seed(std::atoi(argv[1]));
    bool isPow = pick(0, 1);
    int m = length(), n = length();
    std::cout << (isPow ? "pow " : "sqrt ") << m << ' ' << n;
    if (isPow) {
        int kind = pick(0, 3);
        unsigned long long k = kind == 0 ? pick(0, 3) : kind == 1 ? pick(4, 50)
                             : kind == 2 ? 998244352ULL + pick(0, 3) : 1000000000000000000ULL - pick(0, 3);
        std::cout << ' ' << k << '\n';
        int zeros = pick(0, 3) == 0 ? pick(0, m) : 0;       // leading zeros exercise the shift
        for (int i = 0; i < m; ++i) std::cout << (i ? " " : "") << (i < zeros ? 0 : coeff());
    } else {
        std::cout << "\n1";
        for (int i = 1; i < m; ++i) std::cout << ' ' << coeff();
    }
    std::cout << '\n';
}
