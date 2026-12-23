#include "io.hpp"
#include "shift.hpp"
int main() {
    int n, c;
    std::cin >> n >> c;
    print_poly(taylor_shift(read_poly(n + 1), ((c % MOD) + MOD) % MOD));
}
