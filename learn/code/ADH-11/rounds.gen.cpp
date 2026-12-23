#include <algorithm>
#include <cstdlib>
#include <iostream>
#include <numeric>
#include <random>
#include <vector>
int main(int, char** argv) {
    std::mt19937 rng(std::atoi(argv[1]));
    int n = 1 + rng() % 6;
    std::vector<int> p(n);
    std::iota(p.begin(), p.end(), 1);
    std::shuffle(p.begin(), p.end(), rng);
    std::cout << n << '\n';
    for (int v : p) std::cout << v << ' ';
    std::cout << '\n';
}
