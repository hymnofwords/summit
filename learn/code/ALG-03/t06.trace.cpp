#include "super.hpp"
#include "trace.hpp"
int main() {
    std::vector<int> items{5, 3, 7, 2, 5};
    std::vector<long long> f(8, 0);
    for (int x : items) ++f[x];
    std::vector<std::vector<long long>> col{f};
    for (int b = 0; b < 3; ++b) {
        for (int m = 0; m < 8; ++m)
            if (!((m >> b) & 1)) f[m] += f[m | (1 << b)];
        col.push_back(f);
    }
    std::printf("| Mask | Exact count | After bit 0 | After bit 1 | After bit 2 |\n|---|---:|---:|---:|---:|\n");
    for (int m = 0; m < 8; ++m)
        std::printf("| %s | %lld | %lld | %lld | %lld |\n", bits(m, 3).c_str(), col[0][m], col[1][m], col[2][m], col[3][m]);
    std::printf("\nItems with no bit in common with 001: %lld.\n", [&] {
        std::vector<long long> g(8, 0);
        for (int x : items) ++g[x];
        for (int b = 0; b < 3; ++b)
            for (int m = 0; m < 8; ++m)
                if ((m >> b) & 1) g[m] += g[m ^ (1 << b)];
        return g[7 ^ 1];
    }());
}
