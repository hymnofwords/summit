#include "io.hpp"
int main() {
    int n;
    std::cin >> n;
    Poly f(n + 1, 0);                                  // egf of one team
    int fact = 1;
    for (int k = 1; k <= n; ++k) {
        int w;
        std::cin >> w;
        fact = mul(fact, k);
        f[k] = mul(w, inverse(fact));
    }
    Poly all = series_exp(f, n + 1);                   // egf of a set of teams
    std::cout << mul(all[n], fact) << '\n';
}
