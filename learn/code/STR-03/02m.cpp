#include <iostream>
#include <vector>
#include "str3.hpp"
int main() {
    int n;
    std::cin >> n;
    std::vector<int> a(n);
    for (int& x : a) std::cin >> x;
    std::cout << max_block_xor(a) << "\n";
}
