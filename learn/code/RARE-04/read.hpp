#pragma once
#include <algorithm>
#include <iostream>
#include <vector>
#include "oracles.hpp"

// Input: sites m, then m lines "u v colour" (colours numbered from 0).
struct Network {
    int sites = 0;
    std::vector<Cable> cables;
    std::vector<int> colour, cap;                 // cap is 1 for every colour
};

Network read_network() {
    Network net;
    int m;
    std::cin >> net.sites >> m;
    net.cables.resize(m);
    int colours = 0;
    for (Cable& c : net.cables) {
        std::cin >> c.u >> c.v >> c.colour;
        net.colour.push_back(c.colour);
        colours = std::max(colours, c.colour + 1);
    }
    net.cap.assign(colours, 1);
    return net;
}
