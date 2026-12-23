#include <iostream>
#include "series.hpp"
int main() {
    int n;
    std::cin >> n;
    std::cout << connected_graphs(n)[n] << '\n';
}
