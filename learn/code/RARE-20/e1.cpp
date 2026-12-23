// Example problem E1: the best set of stations in a thin network, or -1 if it is not thin.
#include <iostream>
#include <vector>
#include "main.hpp"
#include "fast.hpp"

// [region solve]
int main() {
    Input in = read_input();
    std::vector<int> order;
    if (!width_two_order(in.g, order)) {
        std::cout << -1 << '\n';
        return 0;
    }
    std::cout << best_set(in.g, in.weight, from_order(in.g, order)) << '\n';
}
// [endregion]
