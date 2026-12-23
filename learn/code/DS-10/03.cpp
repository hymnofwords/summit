#include <iostream>
#include "distinct.hpp"

// [region main]
int main() {
    int n, q;
    std::cin >> n >> q;
    std::vector<int> a(n);
    for (int& v : a) std::cin >> v;
    std::vector<std::pair<int, int>> queries(q);
    for (auto& [l, r] : queries) std::cin >> l >> r;
    for (long long x : countDistinct(a, queries)) std::cout << x << '\n';   // original order
}
// [endregion]
