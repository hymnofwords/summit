#include <string>
#include "io.hpp"
// Input: log|exp m n, then m coefficients (a0 = 1 for log, 0 for exp).
int main() {
    std::string op;
    int m, n;
    std::cin >> op >> m >> n;
    Poly a = read_poly(m);
    print_poly(op == "log" ? series_log(a, n) : series_exp(a, n));
}
