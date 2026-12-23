#include "sos.hpp"
#include "trace.hpp"
int main() {
    std::vector<long long> f{3, 1, 4, 1, 5, 9, 2, 6};
    std::vector<std::vector<long long>> col{f};
    for (int b = 0; b < 3; ++b) {
        for (int m = 0; m < 8; ++m)
            if ((m >> b) & 1) f[m] += f[m ^ (1 << b)];
        col.push_back(f);
    }
    std::printf("| Mask | Start | After bit 0 | After bit 1 | After bit 2 |\n|---|---:|---:|---:|---:|\n");
    for (int m = 0; m < 8; ++m)
        std::printf("| %s | %lld | %lld | %lld | %lld |\n", bits(m, 3).c_str(), col[0][m], col[1][m], col[2][m], col[3][m]);
}
