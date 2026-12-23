#include "show.hpp"
// Labelled graphs: all graphs, their egf, its logarithm, and connected graphs.
int main() {
    int n = 7;
    Poly all(n), egf(n), fact(n, 1);
    for (int i = 0; i < n; ++i) {
        if (i) fact[i] = mul(fact[i - 1], i);
        all[i] = power(2, static_cast<unsigned long long>(i) * (i - 1) / 2);
        egf[i] = mul(all[i], inverse(fact[i]));
    }
    Poly l = series_log(egf, n);
    std::printf("| n | All graphs | Egf coefficient (all / n!) | Coefficient of log | Connected graphs (log times n!) |\n|---:|---:|---|---|---:|\n");
    for (int i = 0; i < n; ++i)
        std::printf("| %d | %d | %s | %s | %d |\n", i, all[i], frac(egf[i]).c_str(), frac(l[i]).c_str(), mul(l[i], fact[i]));
}
