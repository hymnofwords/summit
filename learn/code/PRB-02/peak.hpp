#pragma once
#include <algorithm>
#include <vector>

// Spinner i shows a uniform whole number from 1 to faces[i], independently.
// [region solve]
double expected_peak(const std::vector<int>& faces) {
    int top = *std::max_element(faces.begin(), faces.end());
    double total = 0;
    for (int t = 1; t <= top; ++t) {
        double all_below = 1;  // chance that every spinner shows less than t
        for (int f : faces) all_below *= static_cast<double>(std::min(t - 1, f)) / f;
        total += 1 - all_below;  // chance that the peak is at least t
    }
    return total;
}
// [endregion]
// [region low]
double expected_low(const std::vector<int>& faces) {
    int bottom = *std::min_element(faces.begin(), faces.end());
    double total = 0;
    for (int t = 1; t <= bottom; ++t) {
        double all_at_least = 1;
        for (int f : faces) all_at_least *= static_cast<double>(f - t + 1) / f;
        total += all_at_least;  // chance that the lowest is at least t
    }
    return total;
}
// [endregion]
