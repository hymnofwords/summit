#include "guess.hpp"
#include "io.hpp"
// Input: n N, then n values p(0)..p(n-1). Prints "degree value" or "unsure" (two confirmations needed).
int main() {
    int n;
    unsigned long long N;
    std::cin >> n >> N;
    Fit fit = fit_polynomial(read_poly(n), 2);
    if (!fit.found) std::cout << "unsure\n";
    else std::cout << fit.degree << ' ' << predict(fit, N) << '\n';
}
