#include "io.hpp"
#include "slow.hpp"
int main() {
    int m, n;
    std::cin >> m >> n;
    print_poly(slow_inverse(read_poly(m), n));
}
