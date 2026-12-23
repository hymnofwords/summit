#include "grid.hpp"

int main() {
    std::cout << HalfCells(read_drawing()).regions().size() + 1 << '\n';
}
