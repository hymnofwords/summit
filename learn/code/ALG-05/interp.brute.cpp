#include <string>
#include <vector>
#include "io.hpp"
// Solve the Vandermonde system for the coefficients, then evaluate with Horner.
int main() {
    std::string op;
    int n;
    long long x;
    std::cin >> op >> n >> x;
    Poly xs(n), ys;
    for (int i = 0; i < n; ++i) xs[i] = i;
    if (op != "cons") xs = read_poly(n);
    ys = read_poly(n);
    std::vector<Poly> m(n, Poly(n + 1));
    for (int i = 0; i < n; ++i) {
        int p = 1;
        for (int j = 0; j < n; ++j, p = mul(p, xs[i])) m[i][j] = p;
        m[i][n] = ys[i];
    }
    for (int col = 0; col < n; ++col) {
        int row = col;
        while (m[row][col] == 0) ++row;
        std::swap(m[row], m[col]);
        int f = inverse(m[col][col]);
        for (int& v : m[col]) v = mul(v, f);
        for (int r = 0; r < n; ++r) {
            if (r == col || m[r][col] == 0) continue;
            int g = m[r][col];
            for (int j = 0; j <= n; ++j) m[r][j] = sub(m[r][j], mul(g, m[col][j]));
        }
    }
    int at = static_cast<int>(((x % MOD) + MOD) % MOD), value = 0;
    for (int j = n - 1; j >= 0; --j) value = add(mul(value, at), m[j][n]);
    std::cout << value << '\n';
}
