// Switch panel, teaching version.
// Input: n q, then q lines l r. A row of n lamps starts dark. Each operation flips every lamp from l to r (1-based).
// Output: the number of lamps that are lit at the end.
#include <iostream>
#include <vector>

// [region solve]
// flip[i] = 1 means "the state of lamp i differs from the state of lamp i-1 by one more flip".
// A flip of [l, r] toggles flip[l] and flip[r + 1]; the lamp states are the running XOR of flip.
int litLamps(int n, const std::vector<std::pair<int, int>>& ops) {
    std::vector<int> flip(n + 2, 0);
    for (auto [l, r] : ops) {
        flip[l] ^= 1;
        flip[r + 1] ^= 1;
    }
    int state = 0, lit = 0;
    for (int i = 1; i <= n; ++i) {
        state ^= flip[i];                        // running XOR: the lamp is lit if an odd number of operations cover it
        lit += state;
    }
    return lit;
}
// [endregion]

int main() {
    int n, q;
    std::cin >> n >> q;
    std::vector<std::pair<int, int>> ops(q);
    for (auto& [l, r] : ops) std::cin >> l >> r;
    std::cout << litLamps(n, ops) << "\n";
}
