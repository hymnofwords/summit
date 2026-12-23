#include <algorithm>
#include <cstdlib>
#include <iostream>
#include <numeric>
#include <random>
#include <vector>
int main(int, char** argv) {
    std::mt19937 rng(unsigned(std::atoi(argv[1])));
    int n = 2 + int(rng() % 10), m = int(rng() % (3 * n + 1));
    std::vector<int> name(n);
    std::iota(name.begin(), name.end(), 1);
    std::shuffle(name.begin(), name.end(), rng);  // topological order is hidden
    std::cout << n << ' ' << m << ' ' << name[rng() % 2] << '\n';
    for (int i = 0; i < m; ++i) {
        int a = int(rng() % n), b = int(rng() % (n - 1));
        if (b >= a) ++b;
        std::cout << name[std::min(a, b)] << ' ' << name[std::max(a, b)] << '\n';
    }
}
