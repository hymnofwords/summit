#include "bm.hpp"
#include "io.hpp"
#include "kitamasa.hpp"
int main() {
    int t;
    unsigned long long N;
    std::cin >> t >> N;
    Poly s = read_poly(t);
    if (N < static_cast<unsigned long long>(t)) {
        std::cout << s[N] << '\n';
        return 0;
    }
    Poly c = berlekamp_massey(s);
    std::cout << kitamasa(c, cut(s, static_cast<int>(c.size())), N) << '\n';
}
