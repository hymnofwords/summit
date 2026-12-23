#pragma once
#include <vector>

// Lantern i is lit with probability p[i], independently of the others.
// A block is a longest run of neighbouring lit lanterns.
// [region blocks]
double expected_blocks(const std::vector<double>& p) {
    double total = 0;
    double previous_lit = 0;  // a wall stands before lantern 0, so it is never lit
    for (double lit : p) {
        total += lit * (1 - previous_lit);  // chance that a block starts here
        previous_lit = lit;
    }
    return total;
}
// [endregion]
