#include <cstdio>
#include <initializer_list>
#include "chernoff.hpp"
int main() {
    std::printf("| Fair coin tosses n | Chance of at least 60%% heads (exact) | Markov | Chebyshev | Chernoff |\n|---:|---:|---:|---:|---:|\n");
    for (int n : {20, 100, 500, 1000}) {
        double mean = n / 2.0, c = 1.2;
        std::printf("| %d | %.2e | %.3f | %.3f | %.2e |\n", n, binomial_tail(n, 0.5, (n * 3 + 4) / 5), 1 / c,
                    (n / 4.0) / ((c - 1) * mean * (c - 1) * mean), chernoff_upper(mean, c));
    }
    std::printf("\n| Error of one run | Target for the majority | Runs needed |\n|---:|---:|---:|\n");
    for (double e : {0.1, 0.25, 0.4})
        for (double t : {1e-3, 1e-9}) std::printf("| %.2f | %.0e | %d |\n", e, t, runs_needed(e, t));
}
