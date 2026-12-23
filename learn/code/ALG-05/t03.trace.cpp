#include <algorithm>
#include "show.hpp"
int main() {
    Poly a{1, MOD - 4};                                 // 1 - 4x
    Poly b{1};
    std::printf("**Square root of 1 - 4x.**\n\n| Pass | Terms trusted after | a / b (cut) | New b |\n|---:|---:|---|---|\n");
    int half = inverse(2), pass = 1;
    for (int len = 1; len < 8; len *= 2, ++pass) {
        int next = 2 * len;
        Poly q = cut(multiply(cut(a, next), series_inverse(b, next)), next);
        b.resize(next);
        for (int i = 0; i < next; ++i) b[i] = mul(add(b[i], q[i]), half);
        std::printf("| %d | %d | %s | %s |\n", pass, next, row(q).c_str(), row(b).c_str());
    }
    Poly c(8);
    Poly root = series_sqrt(a, 9);
    for (int i = 0; i < 8; ++i) c[i] = mul(sub(0, root[i + 1]), half);
    std::printf("\nThen (1 - sqrt(1-4x)) / (2x) has coefficients %s.\n\n", row(c).c_str());

    Poly f{MOD - 1, 2, 0, 0, 1}, g{MOD - 1, MOD - 1, 1};     // x^4 + 2x - 1  by  x^2 - x - 1
    Poly rf(f.rbegin(), f.rend()), rg(g.rbegin(), g.rend());
    int m = 3;
    Poly inv = series_inverse(rg, m), rq = cut(multiply(cut(rf, m), inv), m);
    auto [q, r] = divide(f, g);
    std::printf("**Division of x^4 + 2x - 1 by x^2 - x - 1.** Lists show the constant term first.\n\n| Step | Result |\n|---|---|\n");
    std::printf("| reversed dividend, first 3 terms | %s |\n| reversed divisor | %s |\n| 1 / reversed divisor, 3 terms | %s |\n", row(cut(rf, m)).c_str(), row(rg).c_str(), row(inv).c_str());
    std::printf("| reversed quotient | %s |\n| quotient | %s |\n| remainder a - q b | %s |\n", row(rq).c_str(), row(q).c_str(), row(r).c_str());
}
