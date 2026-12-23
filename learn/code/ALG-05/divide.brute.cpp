#include "io.hpp"
#include "slow.hpp"
int main() {
    int n, m;
    std::cin >> n >> m;
    Poly a = read_poly(n), b = read_poly(m);
    auto [q, r] = long_divide(a, b);
    std::cout << q.size() << ' ';
    print_poly(q);
    std::cout << r.size() << ' ';
    print_poly(r);
}
