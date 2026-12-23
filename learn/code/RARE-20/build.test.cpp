// The three builders: every decomposition must pass the checker and respect the true width.
#include <iostream>
#include <numeric>
#include <utility>
#include <vector>
#include "main.hpp"
#include "decomp.hpp"
#include "check.hpp"
#include "exact.hpp"

int main() {
    Input in = read_input();
    int n = in.g.size(), truth = exact_treewidth(in.g);
    std::vector<int> plain(n), two;
    std::iota(plain.begin(), plain.end(), 0);
    bool thin = width_two_order(in.g, two);
    std::vector<std::vector<int>> orders{plain, min_degree_order(in.g)};
    if (thin) orders.push_back(two);
    bool fine = thin == (truth <= 2);
    for (std::size_t k = 0; k < orders.size(); ++k) {
        Decomposition d = from_order(in.g, orders[k]);
        std::vector<std::pair<int, int>> links;
        for (int i = 0; i < n; ++i)
            if (d.parent[i] >= 0) fine = fine && d.parent[i] > i, links.push_back({i, d.parent[i]});
        fine = fine && broken_rule(in.g, d.bag, links) == 0 && d.width() >= truth;
        if (k == 2) fine = fine && d.width() <= 2;
    }
    std::cout << (fine ? "ok" : "BAD") << '\n';
}
