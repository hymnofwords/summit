#pragma once

// Expected number of cycles with length from lo to hi in a random permutation of n items.
// [region solve]
double expected_cycles(int n, int lo, int hi) {
    double total = 0;
    for (int k = lo; k <= hi && k <= n; ++k) total += 1.0 / k;
    return total;
}
// [endregion]
