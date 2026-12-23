#pragma once

// Expected number of flips until k heads in a row. p is the chance of heads, p > 0.
// [region solve]
double flips_for_streak(int k, double p) {
    // With s heads in a row already: E[s] = a + b * E[0].
    // We carry a and c = 1 - b, so no subtraction of close numbers is needed.
    double a = 0, c = 1;  // s = k: E[k] = 0, so a = 0 and b = 0
    for (int s = k - 1; s >= 0; --s) {
        a = 1 + p * a;  // E[s] = 1 + p E[s+1] + (1 - p) E[0]
        c = p * c;
    }
    return a / c;  // E[0] = a + (1 - c) E[0]
}
// [endregion]
