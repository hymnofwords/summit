#include <iostream>
#include "fewest.hpp"

int main() {
    Polygon P = read_polygon();
    std::cout << fewest_cameras(P) << '\n';
}
