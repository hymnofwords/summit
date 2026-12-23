#include <iostream>
#include <vector>
#include "gen.hpp"
int main(int, char** argv) {
    Rng r(argv[1]);
    int n = r.get(1, 8), left = n;
    std::vector<int> count(n + 1, 0);
    while (left > 0) {
        int len = r.get(1, left);
        ++count[len];
        left -= len;
    }
    std::cout << n << '\n';
    for (int len = 1; len <= n; ++len) std::cout << count[len] << ' ';
    std::cout << '\n';
}
