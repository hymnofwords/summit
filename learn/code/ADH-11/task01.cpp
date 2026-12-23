#include <algorithm>
#include <iostream>
#include <string>
#include "lamps.hpp"
int main() {
    int n;
    std::cin >> n;
    std::vector<std::pair<int, int>> edges(n - 1);
    for (auto& [a, b] : edges) std::cin >> a >> b, --a, --b;
    std::string s;
    std::cin >> s;
    std::vector<int> lit;
    for (char c : s) lit.push_back(c - '0');
    auto pressed = darken(n, edges, lit);
    if (!pressed) {
        std::cout << "-1\n";
        return 0;
    }
    std::sort(pressed->begin(), pressed->end());
    std::cout << pressed->size() << '\n';
    for (std::size_t i = 0; i < pressed->size(); ++i) std::cout << (i ? " " : "") << (*pressed)[i] + 1;
    if (!pressed->empty()) std::cout << '\n';
}
