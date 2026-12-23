#include "io.hpp"
// Input: m n, then m coefficients with a0 != 0. Prints the first n coefficients of 1/a.
int main() {
    int m, n;
    std::cin >> m >> n;
    print_poly(series_inverse(read_poly(m), n));
}
