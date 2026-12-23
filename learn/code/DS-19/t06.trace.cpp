#include <iostream>
#include <string>
#include "dst.hpp"

int main() {
    // eight booths "add v", so a combined booth is "add the total"
    std::vector<Fn> v;
    for (int x : {3, 1, 4, 1, 5, 9, 2, 6}) v.push_back({1, x});
    const DisjointSparse d(v);
    std::cout << "| level h | walls before index | stored totals for index 0 1 2 3 4 5 6 7 |\n|---|---|---|\n";
    for (std::size_t h = 0; h < d.level.size(); ++h) {
        std::cout << "| " << h << " | ";
        std::string walls;
        for (int m = 1 << h; m < 8; m += 2 << h) walls += (walls.empty() ? "" : ", ") + std::to_string(m);
        std::cout << walls << " | ";
        for (std::size_t i = 0; i < 8; ++i) std::cout << d.level[h][i].b << (i < 7 ? " " : "");
        std::cout << " |\n";
    }
}
