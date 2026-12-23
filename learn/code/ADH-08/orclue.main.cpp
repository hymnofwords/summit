#include <iostream>
#include "orclue.hpp"
int main() {
    int n, m, bits;
    std::cin >> n >> m >> bits;
    std::vector<OrClue> c(m);
    for (auto& k : c) { std::cin >> k.u >> k.v >> k.w; --k.u; --k.v; }
    std::vector<int> x;
    if (!largest_values(n, bits, c, x)) { std::cout << "NO\n"; return 0; }
    std::cout << "YES";
    for (int v : x) std::cout << ' ' << v;
    std::cout << '\n';
}
