#include <iostream>
#include <vector>
#include "gen.hpp"
int main(int, char** argv) {
    Rng r(argv[1]);
    int n = r.get(1, 4), m = r.get(0, 5), bits = 3;
    std::vector<int> hidden(n);
    for (int& x : hidden) x = r.get(0, 7);
    std::cout << n << ' ' << m << ' ' << bits << '\n';
    for (int i = 0; i < m; ++i) {
        int u = r.get(1, n), v = r.get(1, n);
        int w = hidden[u - 1] | hidden[v - 1];
        if (r.get(1, 100) <= 10) w = r.get(0, 7);
        std::cout << u << ' ' << v << ' ' << w << '\n';
    }
}
