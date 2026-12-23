#include <iostream>
#include "super.hpp"
// Input: n m, then m item masks. Output: for each mask, the number of items containing it.
int main() {
    int n, m;
    std::cin >> n >> m;
    std::vector<int> items(m);
    for (int& x : items) std::cin >> x;
    for (auto x : items_containing(n, items)) std::cout << x << ' ';
    std::cout << '\n';
}
