#include <string>
#include "interp.hpp"
#include "io.hpp"
// Input: cons n x, then y0..y(n-1)   or   any n x, then xs, then ys.
int main() {
    std::string op;
    int n;
    long long x;
    std::cin >> op >> n >> x;
    if (op == "cons") {
        std::cout << lagrange_consecutive(read_poly(n), x) << '\n';
    } else {
        Poly xs = read_poly(n), ys = read_poly(n);
        std::cout << lagrange_any(xs, ys, static_cast<int>(x % MOD)) << '\n';
    }
}
