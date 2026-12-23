#include "io.hpp"
int main() {
    int m, s;
    unsigned long long k;
    std::cin >> m >> s >> k;
    Poly one(s, 0);
    for (int i = 0; i < m; ++i) {
        int value, count;
        std::cin >> value >> count;
        if (value < s) one[value] = add(one[value], count % MOD);
    }
    print_poly(series_pow(one, k, s));
}
