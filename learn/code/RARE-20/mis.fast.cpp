#include <iostream>
#include "main.hpp"
#include "fast.hpp"

int main() {
    Input in = read_input();
    Decomposition d = from_order(in.g, min_degree_order(in.g));
    std::cout << best_set(in.g, in.weight, d) << '\n';
}
