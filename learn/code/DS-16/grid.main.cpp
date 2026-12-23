#include <iostream>
#include "grid.hpp"
// Input: R C h w, then R grid rows, then h stamp rows.
int main() {
    int r, c, h, w;
    std::cin >> r >> c >> h >> w;
    std::vector<std::string> grid(r), stamp(h);
    for (auto& s : grid) std::cin >> s;
    for (auto& s : stamp) std::cin >> s;
    std::cout << count_stamp(grid, stamp) << ' ' << count_squares(grid) << '\n';
}
