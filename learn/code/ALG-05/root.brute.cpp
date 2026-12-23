#include <string>
#include "io.hpp"
#include "slow.hpp"
// pow: repeated squaring with schoolbook products cut at n.
static Poly product(const Poly& a, const Poly& b, int n) {
    Poly c(n, 0);
    for (int i = 0; i < n; ++i)
        for (int j = 0; i + j < n; ++j) c[i + j] = add(c[i + j], mul(a[i], b[j]));
    return c;
}
int main() {
    std::string op;
    int m, n;
    std::cin >> op >> m >> n;
    unsigned long long k = 0;
    if (op == "pow") std::cin >> k;
    Poly a = read_poly(m);
    if (op == "sqrt") {
        print_poly(slow_sqrt(a, n));
        return 0;
    }
    Poly base = cut(a, n), result(n, 0);
    result[0] = 1;
    for (; k; k >>= 1, base = product(base, base, n))
        if (k & 1) result = product(result, base, n);
    print_poly(result);
}
