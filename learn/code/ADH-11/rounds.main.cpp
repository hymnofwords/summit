#include <iostream>
#include "rounds.hpp"
// Input: n, then the places (1..n) each box belongs in. Output: the number of rounds, after performing them.
int main() {
    int n;
    std::cin >> n;
    std::vector<int> goal(n);
    for (int& g : goal) std::cin >> g, --g;
    auto rounds = twoRounds(goal);
    std::vector<int> box = goal;                                // box[i] = home of the box now in place i
    for (const Round& r : rounds) {
        std::vector<bool> touched(n, false);
        for (auto [a, b] : r) {
            if (touched[a] || touched[b] || a == b) return 1;
            touched[a] = touched[b] = true;
            std::swap(box[a], box[b]);
        }
    }
    for (int i = 0; i < n; ++i)
        if (box[i] != i) return 1;
    std::cout << rounds.size() << '\n';
}
