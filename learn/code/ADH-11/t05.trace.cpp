#include <cstdio>
#include <string>
#include <set>
#include "tree.hpp"
// Five hidden cables: 1-3, 3-5, 5-2, 2-4, 4-3. Prints every question findTree asks.
int main() {
    std::set<std::pair<int, int>> e;
    for (auto [a, b] : {std::pair{0, 2}, {2, 4}, {4, 1}, {1, 3}, {3, 2}}) e.insert({a, b}), e.insert({b, a});
    auto text = [](const std::vector<int>& v) {
        std::string s = "{";
        for (std::size_t i = 0; i < v.size(); ++i) s += (i ? "," : "") + std::to_string(v[i] + 1);
        return s + "}";
    };
    int asked = 0;
    std::printf("| Question | Side A | Side B | Answer |\n|---:|---|---|---|\n");
    auto tree = findTree(5, [&](const std::vector<int>& a, const std::vector<int>& b) {
        bool yes = false;
        for (int x : a)
            for (int y : b) yes = yes || e.count({x, y});
        std::printf("| %d | %s | %s | %s |\n", ++asked, text(a).c_str(), text(b).c_str(), yes ? "yes" : "no");
        return yes;
    });
    std::printf("\nTree cables, in the order found:");
    for (auto [a, b] : tree) std::printf(" %d-%d", a + 1, b + 1);
    std::printf(". Questions: %d, limit %lld.\n", asked, findTreeLimit(5));
}
