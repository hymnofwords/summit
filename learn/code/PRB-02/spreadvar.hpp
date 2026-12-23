#pragma once
#include <utility>
#include <vector>

// Mean and variance of the number of blocks of lit lanterns.
// [region solve]
std::pair<double, double> block_mean_var(const std::vector<double>& p) {
    double mean = 0, var = 0;
    double previous_lit = 0, previous_start = 0;
    for (double lit : p) {
        double start = lit * (1 - previous_lit);  // chance a block starts here
        mean += start;
        var += start * (1 - start);           // variance of one indicator
        var -= 2 * previous_start * start;    // neighbours cannot both start a block
        previous_lit = lit;
        previous_start = start;
    }
    return {mean, var};
}
// [endregion]
// Mean and variance of the number of pairs of people who share a birthday.
// [region pairs]
std::pair<double, double> shared_pairs(int people, int days) {
    double pairs = people * (people - 1) / 2.0;
    double same = 1.0 / days;           // chance that one given pair matches
    double mean = pairs * same;         // linearity
    double var = pairs * same * (1 - same);  // any two pairs have covariance 0
    return {mean, var};
}
// [endregion]
