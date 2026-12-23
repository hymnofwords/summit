#include <iostream>
#include "main.hpp"
#include "slow.hpp"

int main() {
    Input in = read_input();
    Decomposition d = from_order(in.g, min_degree_order(in.g));
    std::cout << best_set_slow(in.g, in.weight, d) << '\n';
}
