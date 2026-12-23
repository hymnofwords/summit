#include <iostream>
#include "intersect.hpp"
#include "read.hpp"

int main() {
    Network net = read_network();
    int m = (int)net.cables.size();
    auto forest = forest_rule(net.sites, net.cables);
    auto colours = colour_rule(net.colour, net.cap);

    std::vector<char> reached;
    std::vector<char> in = intersect(m, forest, colours, &reached);

    // [region certificate]
    // Grow a largest independent set inside `part`, one item at a time.
    auto rank = [&](auto& ok, const std::vector<char>& part) {
        std::vector<char> pick(m, 0);
        int size = 0;
        for (int i = 0; i < m; ++i) {
            if (!part[i]) continue;
            pick[i] = 1;
            if (ok(pick)) ++size;
            else pick[i] = 0;
        }
        return size;
    };
    std::vector<char> unreached(m);
    for (int i = 0; i < m; ++i) unreached[i] = !reached[i];
    int bound = rank(forest, unreached) + rank(colours, reached);
    // [endregion]

    int size = 0;
    for (char c : in) size += c;
    bool good = forest(in) && colours(in) && bound == size;
    std::cout << size << ' ' << (good ? "proved" : "WRONG") << '\n';
}
