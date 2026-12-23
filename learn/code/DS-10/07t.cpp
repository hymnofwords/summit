#include <iostream>
#include "nodemaps.hpp"
int main() {
    MapTree t({4, 1, 3, 1, 4, 2, 1, 3});
    int l = 1, r = 6, total = 0;
    std::cout << "| Step | Node map (value: copies) | Copies of 1 | Smallest value ≥ 2 |\n|---|---|---|---|\n";
    int step = 0;
    t.cover(l, r, [&](const std::map<int, int>& m) {
        std::cout << "| " << ++step << " | ";
        for (auto [v, c] : m) std::cout << v << ":" << c << ' ';
        auto one = m.find(1);
        int c = one == m.end() ? 0 : one->second;
        total += c;
        auto ge = m.lower_bound(2);
        std::cout << "| " << c << " | " << (ge == m.end() ? std::string("none") : std::to_string(ge->first)) << " |\n";
    });
    std::cout << "| all | | " << total << " | " << t.smallestAtLeast(l, r, 2) << " |\n";
}
