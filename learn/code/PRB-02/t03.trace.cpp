#include <algorithm>
#include <cstdio>
#include "peak.hpp"
int main() {
    std::vector<int> faces{2, 3, 6};
    std::printf("| t | Spinner 2 below t | Spinner 3 below t | Spinner 6 below t | All below t | Peak at least t |\n|---:|---:|---:|---:|---:|---:|\n");
    int sum = 0;
    for (int t = 1; t <= 6; ++t) {
        int a = std::min(t - 1, 2), b = std::min(t - 1, 3), c = std::min(t - 1, 6);
        sum += 36 - a * b * c;
        std::printf("| %d | %d/2 | %d/3 | %d/6 | %d/36 | %d/36 |\n", t, a, b, c, a * b * c, 36 - a * b * c);
    }
    std::printf("\nThe last column adds to %d/36 = %.6f. The function prints %.6f.\n", sum, sum / 36.0, expected_peak(faces));
}
