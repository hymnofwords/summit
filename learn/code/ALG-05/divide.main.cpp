#include "io.hpp"
// Input: n m, then a (n terms) and b (m terms, not all zero). Prints |q| q and |r| r.
int main() {
    int n, m;
    std::cin >> n >> m;
    Poly a = read_poly(n), b = read_poly(m);
    auto [q, r] = divide(a, b);
    std::cout << q.size() << ' ';
    print_poly(q);
    std::cout << r.size() << ' ';
    print_poly(r);
}
