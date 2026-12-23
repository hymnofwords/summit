#include <string>
#include "io.hpp"
// Input: sqrt m n  (a0 = 1)   or   pow m n k
int main() {
    std::string op;
    int m, n;
    std::cin >> op >> m >> n;
    unsigned long long k = 0;
    if (op == "pow") std::cin >> k;
    Poly a = read_poly(m);
    print_poly(op == "pow" ? series_pow(a, k, n) : series_sqrt(a, n));
}
