#include "guess.hpp"
#include "io.hpp"
int main() {
    int t;
    unsigned long long N;
    std::cin >> t >> N;
    Fit fit = fit_polynomial(read_poly(t), 2);
    if (!fit.found) std::cout << "unsure\n";
    else std::cout << fit.degree << ' ' << predict(fit, N) << '\n';
}
