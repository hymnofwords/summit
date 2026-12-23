#include <iostream>
#include "naive.hpp"

// The six-vertex trap, starting from the matching 1-2, 3-4, searched from 0.
int main() {
    for (int order = 0; order < 2; ++order) {
        int a = order ? 4 : 3, b = order ? 3 : 4;
        Graph g{{1}, {0, 2}, {1, a, b}, {2, 4, 5}, {2, 3}, {3}};
        std::vector<int> mate{-1, 2, 1, 4, 3, -1}, used(6, 0);
        bool found = naive_augment(g, 0, mate, used);
        std::cout << "vertex 2 tries " << a << " before " << b << ": " << (found ? "path found" : "no path found") << '\n';
    }
}
