#include "grid.hpp"

int main() {
    auto regions = HalfCells(read_drawing()).regions();
    std::cout << regions.size() << '\n';
    for (auto [area, walls] : regions) std::cout << area << ' ' << walls << '\n';
}
