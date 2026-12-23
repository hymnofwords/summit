#include <iostream>
#include "conv.hpp"
int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int b, m;
    std::cin >> b >> m;
    Table count(std::size_t{1} << b, 0);
    for (int i = 0; i < m; ++i) {
        int x;
        std::cin >> x;
        ++count[x];
    }
    Table pairs = xor_convolution(count, count);
    pairs[0] -= m;  // each card matched with itself
    for (std::size_t k = 0; k < pairs.size(); ++k) std::cout << pairs[k] / 2 << (k + 1 < pairs.size() ? ' ' : '\n');
}
