#include "conv.hpp"
#include "trace.hpp"
static void show(const char* name, const Table& t) {
    std::printf("| %s |", name);
    for (auto x : t) std::printf(" %lld |", x);
    std::printf("\n");
}
int main() {
    Table a{1, 2, 0, 1}, b{3, 1, 1, 0};
    std::printf("| Row | 00 | 01 | 10 | 11 |\n|---|---:|---:|---:|---:|\n");
    show("a", a);
    show("b", b);
    Table za = a, zb = b;
    subset_sums(za);
    subset_sums(zb);
    show("a summed over submasks", za);
    show("b summed over submasks", zb);
    Table p(4);
    for (int m = 0; m < 4; ++m) p[m] = za[m] * zb[m];
    show("product", p);
    show("OR convolution", or_convolution(a, b));
    show("AND convolution", and_convolution(a, b));
    Table wa = a, wb = b;
    walsh(wa);
    walsh(wb);
    show("walsh(a)", wa);
    show("walsh(b)", wb);
    for (int m = 0; m < 4; ++m) p[m] = wa[m] * wb[m];
    show("walsh product", p);
    show("XOR convolution", xor_convolution(a, b));
    show("subset convolution", subset_convolution(a, b));
}
