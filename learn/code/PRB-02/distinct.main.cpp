#include <iostream>
#include "distinct.hpp"
int main() {
    int n;
    std::cin >> n;
    std::vector<int> a(n);
    for (int& x : a) std::cin >> x;
    std::cout << sum_distinct(a) << '\n';
}
