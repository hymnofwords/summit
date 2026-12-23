#include <iostream>
#include "fast.hpp"
#include "read.hpp"

int main() {
    Network net = read_network();
    std::vector<char> in = colourful_forest(net.sites, net.cables, (int)net.cap.size());
    int size = 0;
    for (char c : in) size += c;
    bool good = forest_rule(net.sites, net.cables)(in) && colour_rule(net.colour, net.cap)(in);
    std::cout << size << ' ' << (good ? "proved" : "WRONG") << '\n';
}
