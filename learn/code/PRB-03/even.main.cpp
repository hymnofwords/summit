#include <iostream>
#include "multiset.hpp"
int main() {
    int n;
    std::cin >> n;
    std::vector<int> a(n);
    for (int& v : a) std::cin >> v;
    std::cout << even_segments(a, std::chrono::steady_clock::now().time_since_epoch().count()) << '\n';
}
