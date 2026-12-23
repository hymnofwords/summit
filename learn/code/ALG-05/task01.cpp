#include "io.hpp"
int main() {
    int n, m;
    std::cin >> n >> m;
    Poly denom(n + 1, 0);                              // 1 - sum of colours * x^length
    denom[0] = 1;
    for (int i = 0; i < m; ++i) {
        int len, colours;
        std::cin >> len >> colours;
        if (len <= n) denom[len] = sub(denom[len], colours);
    }
    Poly ways = series_inverse(denom, n + 1);
    print_poly(Poly(ways.begin() + 1, ways.end()));
}
