#include <iostream>
#include "fisk.hpp"

// [region main]
int main() {
    Polygon P = read_polygon();
    std::vector<int> chosen = guards(P);
    std::cout << chosen.size() << '\n';
    for (int v : chosen) std::cout << v << ' ';
    std::cout << '\n';
}
// [endregion]
