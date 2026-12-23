#pragma once
#include <cmath>
#include <vector>

// [region tail]
// Exact chance of at least `need` successes in n independent trials of chance p.
inline double binomial_tail(int n, double p, int need) {
    std::vector<double> ways(n + 1, 0);  // ways[s] = chance of s successes so far
    ways[0] = 1;
    for (int i = 0; i < n; ++i)
        for (int s = i + 1; s >= 0; --s) ways[s] = ways[s] * (1 - p) + (s ? ways[s - 1] * p : 0);
    double total = 0;
    for (int s = need < 0 ? 0 : need; s <= n; ++s) total += ways[s];
    return total;
}
// Chernoff: P(T >= c * mean) <= exp(-(c ln c - c + 1) * mean), for c >= 1.
inline double chernoff_upper(double mean, double c) { return std::exp(-(c * std::log(c) - c + 1) * mean); }
// [endregion]

// [region majority]
// Smallest odd number of runs whose majority is wrong with chance at most target.
// Each run is wrong independently with chance error < 1/2.
inline int runs_needed(double error, double target) {
    int runs = 1;
    while (binomial_tail(runs, error, runs / 2 + 1) > target) runs += 2;
    return runs;
}
// [endregion]
