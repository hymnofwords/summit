#include <iostream>
#include "residue.hpp"
int main() {
    std::string n; int D, r;
    std::cin >> n >> D >> r;
    Pair a = residue_forward(n, D, r);
    std::cout << a.count << ' ' << a.total << '\n';
}
