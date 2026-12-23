#include "bm.hpp"
#include "io.hpp"
int main() {
    int n;
    std::cin >> n;
    Poly c = berlekamp_massey(read_poly(n));
    std::cout << c.size() << ' ';
    print_poly(c);
}
