#include <algorithm>
#include <climits>
#include <iostream>
#include <vector>
#include "gomory_hu.hpp"
#include "read.hpp"

int main() {
    Input in = read_network();
    CutTree tree = gomory_hu(in.n, in.edges);
    int q;
    std::cin >> q;
    for (long long k; q--;) {
        std::cin >> k;
        int groups = in.n;
        for (int v = 1; v < in.n; ++v)
            if (tree.value[v] >= k) --groups;
        std::cout << groups << '\n';
    }
}
