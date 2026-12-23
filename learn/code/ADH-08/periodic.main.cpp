#include <iostream>
#include "periodic.hpp"
int main() {
    std::size_t n, k;
    std::cin >> n >> k;
    std::vector<long long> a(n);
    for (auto& x : a) std::cin >> x;
    std::cout << fewest_changes(a, k) << '\n';
}
