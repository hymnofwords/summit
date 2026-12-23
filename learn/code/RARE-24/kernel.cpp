#include <iostream>
#include "kernel.hpp"

// [region main]
int main() {
    Polygon P = read_polygon();
    std::cout << (one_camera(P) ? "YES" : "NO") << '\n';
}
// [endregion]
