#include <iostream>
#include "votes.hpp"
int main() {
    int n;
    std::cin >> n;
    std::vector<int> a(n);
    for (auto& x : a) std::cin >> x;
    std::cout << majority(a) << '\n';
}
