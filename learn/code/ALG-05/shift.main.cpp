#include "io.hpp"
#include "shift.hpp"
// Input: n c, then n coefficients.
int main() {
    int n, c;
    std::cin >> n >> c;
    print_poly(taylor_shift(read_poly(n), c));
}
