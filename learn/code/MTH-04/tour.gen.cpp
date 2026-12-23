#include <iostream>
#include <string>
#include <vector>
#include "gen.hpp"
int main(int, char** argv) {
    Rng r(argv[1]);
    int n = static_cast<int>(r.get(1, 9));
    std::vector<std::string> b(n, std::string(n, '0'));
    for (int u = 0; u < n; ++u)
        for (int v = u + 1; v < n; ++v) (r.get(0, 1) ? b[u][v] : b[v][u]) = '1';
    std::cout << n << '\n';
    for (auto& s : b) std::cout << s << '\n';
}
