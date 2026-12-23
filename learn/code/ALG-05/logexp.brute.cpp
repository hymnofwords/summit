#include <string>
#include "io.hpp"
#include "slow.hpp"
int main() {
    std::string op;
    int m, n;
    std::cin >> op >> m >> n;
    Poly a = read_poly(m);
    print_poly(op == "log" ? slow_log(a, n) : slow_exp(a, n));
}
