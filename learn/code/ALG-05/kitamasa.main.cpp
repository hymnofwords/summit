#include "io.hpp"
#include "kitamasa.hpp"
// Input: k n, then c1..ck, then a0..a(k-1). Prints a_n by both versions.
int main() {
    int k;
    unsigned long long n;
    std::cin >> k >> n;
    Poly c = read_poly(k), first = read_poly(k);
    std::cout << kitamasa(c, first, n) << ' ' << kitamasa_fast(c, first, n) << '\n';
}
