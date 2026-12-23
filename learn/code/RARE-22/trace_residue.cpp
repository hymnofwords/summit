// n, then k r, then the members of the set.
#include <iostream>
#include <string>
#include "residue.hpp"
int main() {
    int n, k, r, x;
    std::cin >> n >> k >> r;
    Residues set(n, 64);
    while (std::cin >> x) set.toggle(x);
    auto show = [&](Word w) {
        std::string out = "`";
        for (int i = 0; i < n; ++i) out += w >> i & 1 ? '1' : '0';
        return out + "`";
    };
    std::cout << "| Row (number 0 on the left) | Value |\n|---|---|\n";
    std::cout << "| members of the set | " << show(set.live[0]) << " |\n";
    std::cout << "| mask: 0, " << k << ", " << 2 * k << ", ... | " << show(set.every[k][0]) << " |\n";
    std::cout << "| the same, moved on by " << r << " | " << show(set.every[k][0] << r) << " |\n";
    std::cout << "| members AND moved | " << show(set.live[0] & (set.every[k][0] << r)) << " |\n";
    std::cout << "| count | " << set.count(k, r) << " |\n";
}
