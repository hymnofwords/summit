#include "io.hpp"
#include "shift.hpp"
int main() {
    int n, c;
    std::cin >> n >> c;
    print_poly(slow_shift(read_poly(n), c));
}
