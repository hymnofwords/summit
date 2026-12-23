// Safe look-ups with at(), teaching version.
// Input: n (0 <= n <= 50) and n values, then q (1 <= q <= 50) and q indices (any int).
// Output: for each index, the value, or a message if the index is outside 0..n-1.
#include <iostream>
#include <stdexcept>
#include <vector>

int main() {
    int n;
    std::cin >> n;
    std::vector<int> values(n);
    for (int i = 0; i < n; i++) std::cin >> values[i];
    int q;
    std::cin >> q;
    // [region at]
    for (int k = 0; k < q; k++) {
        int index;
        std::cin >> index;
        try {
            // at() checks the index first. A bad index throws std::out_of_range
            // instead of quietly reading someone else's memory.
            std::cout << values.at(index) << '\n';
        } catch (const std::out_of_range&) {
            std::cout << "index " << index << " is outside 0.." << n - 1 << '\n';
        }
    }
    // [endregion]
    return 0;
}
