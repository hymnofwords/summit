// Schedule gaps, teaching version: difference constraints solved with Bellman-Ford.
// Input: n m, then m rules a b c meaning x_b - x_a <= c. Every x_i is an integer and must be at most 0.
// Output: the largest possible value of x_1 + ... + x_n, or NO if the rules cannot all hold.
#include <array>
#include <iostream>
#include <vector>
// [region solve]
// Returns false when the rules contradict each other; otherwise x[i] is the largest feasible value of x_i (all <= 0).
bool solveGaps(int n, const std::vector<std::array<int, 3>>& rules, std::vector<long long>& x) {
    x.assign(n + 1, 0);                                            // a hidden start node joins every node with cost 0
    for (int round = 1; round <= n; ++round) {
        bool changed = false;
        for (auto [a, b, c] : rules)                               // x_b <= x_a + c  is an edge a -> b of cost c
            if (x[a] + c < x[b]) {
                x[b] = x[a] + c;
                changed = true;
            }
        if (!changed) return true;
    }
    return false;                                                  // still changing after n rounds: a negative cycle
}
// [endregion]

int main() {
    int n, m;
    std::cin >> n >> m;
    std::vector<std::array<int, 3>> rules(m);
    for (auto& r : rules) std::cin >> r[0] >> r[1] >> r[2];
    std::vector<long long> x;
    if (!solveGaps(n, rules, x)) {
        std::cout << "NO\n";
        return 0;
    }
    long long sum = 0;
    for (int i = 1; i <= n; ++i) sum += x[i];
    std::cout << sum << "\n";
}
