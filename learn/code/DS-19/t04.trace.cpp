#include <algorithm>
#include <iostream>
#include <string>
#include "knap.hpp"

static void walk(TimeKnapsack& s, int k, int lo, int hi, std::vector<std::int64_t> best) {
    std::string added;
    for (const Item& it : s.node[std::size_t(k)]) {
        for (int c = s.capacity; c >= it.weight; --c) best[std::size_t(c)] = std::max(best[std::size_t(c)], best[std::size_t(c - it.weight)] + it.value);
        added += (added.empty() ? "" : ", ") + std::string("(") + std::to_string(it.weight) + ", " + std::to_string(it.value) + ")";
    }
    std::cout << "| " << lo << ".." << hi << " | " << (added.empty() ? "none" : added) << " | ";
    for (std::size_t c = 0; c < best.size(); ++c) std::cout << best[c] << (c + 1 < best.size() ? " " : "");
    std::cout << " |\n";
    if (lo == hi) return;
    const int mid = (lo + hi) / 2;
    walk(s, 2 * k, lo, mid, best);
    walk(s, 2 * k + 1, mid + 1, hi, best);
}
int main() {
    TimeKnapsack s(5, {5, 5, 5, 5});                 // four questions, each asks capacity 5
    s.add(0, 3, {2, 3});
    s.add(0, 1, {3, 4});
    s.add(2, 3, {1, 2});
    s.add(3, 3, {2, 5});
    std::cout << "| node (questions) | items added here (weight, value) | best value for capacity 0 1 2 3 4 5 |\n|---|---|---|\n";
    walk(s, 1, 0, 3, std::vector<std::int64_t>(6, 0));
}
