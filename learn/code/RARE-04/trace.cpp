#include <iostream>
#include <sstream>
#include <string>
#include <vector>

struct Step { std::vector<char> in; std::vector<int> from; int end; };
std::vector<Step> steps;
#define ON_ROUND(in, from, end) steps.push_back({in, from, end})
#include "intersect.hpp"
#include "read.hpp"

static std::string names(const std::vector<int>& list) {
    std::string out;
    for (int v : list) out += (out.empty() ? "" : ", ") + std::to_string(v);
    return out.empty() ? "none" : out;
}

int main() {
    Network net = read_network();
    int m = (int)net.cables.size();
    auto forest = forest_rule(net.sites, net.cables);
    auto colours = colour_rule(net.colour, net.cap);
    intersect(m, forest, colours);
    std::cout << "| Search | Chosen before | Loop test allows | Colour test allows | Path found | Chosen after |\n"
                 "|---|---|---|---|---|---|\n";
    int round = 0;
    for (const Step& s : steps) {
        std::vector<int> before, free1, free2, path, after;
        std::vector<char> next = s.in;
        for (int x = 0; x < m; ++x) {
            if (s.in[x]) { before.push_back(x); continue; }
            std::vector<char> more = s.in;
            more[x] = 1;
            if (forest(more)) free1.push_back(x);
            if (colours(more)) free2.push_back(x);
        }
        for (int v = s.end; v >= 0; v = s.from[v]) path.insert(path.begin(), v), next[v] ^= 1;
        for (int x = 0; x < m; ++x)
            if (next[x]) after.push_back(x);
        std::string shown;
        for (int v : path) shown += (shown.empty() ? "" : " → ") + std::string(s.in[v] ? "−" : "+") + std::to_string(v);
        std::cout << "| " << ++round << " | " << names(before) << " | " << names(free1) << " | " << names(free2)
                  << " | " << (shown.empty() ? "none, stop" : shown) << " | " << names(after) << " |\n";
    }
}
