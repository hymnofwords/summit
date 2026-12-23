#include <iostream>
int main() {
    long long p, m, x, y;
    std::cin >> p >> m >> x >> y;
    // Each rule (a, b) matches one ordered pair of different residues, so x and y do not matter.
    // Count those pairs that fold into the same slot.
    long long size = p / m, bigger = p % m;
    std::cout << bigger * (size + 1) * size + (m - bigger) * size * (size - 1) << '\n';
}
