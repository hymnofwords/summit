#include <iostream>
#include "residue.hpp"
int main() {
    std::string n; int D, r;
    std::cin >> n >> D >> r;
    Pair a = Residue(n, D, r).go(0, 0, true);
    std::cout << a.count << ' ' << a.total << '\n';
}
