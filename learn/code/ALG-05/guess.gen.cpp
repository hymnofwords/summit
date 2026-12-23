#include <vector>
#include "gen.hpp"
int main(int, char** argv) {
    rng.seed(std::atoi(argv[1]));
    int n = pick(1, 10), d = pick(0, 8);
    bool noise = pick(0, 4) == 0;
    std::vector<long long> c(d + 1);
    for (auto& v : c) v = coeff();
    unsigned long long N = pick(0, 1) ? pick(0, 30) : 1000000000000000000ULL - pick(0, 100);
    std::cout << n << ' ' << N << '\n';
    int bad = noise ? pick(0, n - 1) : -1;
    for (int i = 0; i < n; ++i) {
        long long v = 0;
        for (int j = d; j >= 0; --j) v = (v * i + c[j]) % 998244353;
        if (i == bad) v = (v + 1) % 998244353;
        std::cout << v << ' ';
    }
    std::cout << '\n';
}
