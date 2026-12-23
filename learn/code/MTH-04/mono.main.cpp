#include <iostream>
#include <set>
#include "mono.hpp"
int main() {
    int n;
    std::cin >> n;
    std::vector<int> a(n);
    for (auto& x : a) std::cin >> x;
    int up = 0, down = 0;
    std::set<std::pair<int, int>> distinct;
    for (auto p : labels(a)) {
        up = std::max(up, p.first);
        down = std::max(down, p.second);
        distinct.insert(p);
    }
    std::cout << up << ' ' << down << ' ' << distinct.size() << ' ' << (static_cast<long long>(up) * down >= n) << '\n';
}
