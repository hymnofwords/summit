#include "kitamasa.hpp"
#include "shift.hpp"
#include "show.hpp"
// x^13 modulo x^2 - x - 1, bit by bit, then a small Taylor shift.
int main() {
    Poly rule{MOD - 1, MOD - 1, 1}, r{1};
    unsigned n = 13;
    std::printf("| Bit of 13 | Exponent so far | Remainder (constant, x) |\n|---:|---:|---|\n");
    unsigned so = 0;
    for (int bit = 3; bit >= 0; --bit) {
        int b = (n >> bit) & 1;
        r = multiply(r, r);
        if (b) r.insert(r.begin(), 0);
        r = divide(r, rule).second;
        so = 2 * so + b;
        std::printf("| %d | %u | %s |\n", b, so, row(cut(r, 2)).c_str());
    }
    std::printf("\nWith a_0 = 0 and a_1 = 1 the answer is %d.\n\n", kitamasa({1, 1}, {0, 1}, 13));
    Poly f{5, MOD - 4, 1};
    std::printf("**Shifting f(x) = x^2 - 4x + 5 by 3.**\n\n| i | a_i times i! (reversed order) | 3^i / i! | Product coefficient n-1-i | Result b_i |\n|---:|---:|---|---:|---:|\n");
    Poly left{2, MOD - 4, 5}, right{1, 3, mul(9, inverse(2))};
    Poly p = multiply(left, right), out = taylor_shift(f, 3);
    for (int i = 0; i < 3; ++i)
        std::printf("| %d | %s | %s | %s | %s |\n", i, frac(left[i]).c_str(), frac(right[i]).c_str(), frac(p[2 - i]).c_str(), frac(out[i]).c_str());
}
