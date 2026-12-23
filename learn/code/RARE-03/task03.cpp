#include <algorithm>
#include <climits>
#include <iostream>
#include <vector>
#include "gomory_hu.hpp"
#include "read.hpp"

int main() {
    Input in = read_network();
    CutTree tree = gomory_hu(in.n, in.edges);
    auto best = all_pairs(tree);
    int q;
    std::cin >> q;
    for (int c; q--;) {
        int first;
        std::cin >> c >> first;
        long long weakest = LLONG_MAX;
        for (int x; --c > 0;) {
            std::cin >> x;
            weakest = std::min(weakest, best[first][x]);
        }
        std::cout << weakest << '\n';
    }
}
