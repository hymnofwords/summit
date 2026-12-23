#pragma once
#include <vector>

// A bag holds count[c] marbles of colour c. You draw k marbles without putting any back.
// [region solve]
double expected_colours(const std::vector<int>& count, int k) {
    int n = 0;
    for (int c : count) n += c;
    double total = 0;
    for (int c : count) {
        double missing = 1;  // chance that no marble of this colour is drawn
        for (int i = 0; i < k; ++i) {
            int left = n - i, others = n - c - i;
            missing *= others > 0 ? static_cast<double>(others) / left : 0.0;
        }
        total += 1 - missing;  // indicator "this colour appears"
    }
    return total;
}
// [endregion]
