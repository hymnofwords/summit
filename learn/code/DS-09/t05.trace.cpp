#include "trace.hpp"
#include "progression.hpp"
int main() {
    ProgressionTree t(std::vector<long long>(8, 0));
    t.add(1, 6, 2, 3);
    std::cout << "| Node | Covers | sum | first | step |\n|---|---|---|---|---|\n";
    level_order(8, [&](int k, int lo, int hi) {
        if (t.t[k].sum != 0) std::cout << "| " << k << " | " << range(lo, hi) << " | " << t.t[k].sum << " | " << t.t[k].first << " | " << t.t[k].step << " |\n";
    });
    ProgressionTree copy = t;
    std::cout << "\n| Position | 0 | 1 | 2 | 3 | 4 | 5 | 6 | 7 |\n|---|---|---|---|---|---|---|---|---|\n| Added |";
    for (int i = 0; i < 8; ++i) std::cout << ' ' << copy.query(i, i) << " |";
    std::cout << "\n\n| Operation | Answer |\n|---|---|\n| sum of [2, 4] | " << t.query(2, 4) << " |\n";
    t.add(3, 5, 10, -10);
    std::cout << "| add 10, 0, -10 along [3, 5] | |\n| sum of [0, 7] | " << t.query(0, 7) << " |\n| value at 5 | " << t.query(5, 5) << " |\n";
}
