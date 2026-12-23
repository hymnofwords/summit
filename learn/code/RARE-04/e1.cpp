#include <iostream>
#include "fast.hpp"
#include "read.hpp"

int main() {
    Network net = read_network();
    // [region answer]
    std::vector<char> in = colourful_forest(net.sites, net.cables, (int)net.cap.size());
    int size = 0;
    for (char c : in) size += c;
    std::cout << (size == net.sites - 1 ? "yes" : "no") << '\n';
    // [endregion]
}
