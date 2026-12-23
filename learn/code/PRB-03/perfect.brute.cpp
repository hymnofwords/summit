#include <cstdint>
#include <iostream>
#include <set>
int main() {
    int n, q;
    std::cin >> n >> q;
    std::set<std::uint32_t> set;
    std::uint32_t x;
    while (n--) { std::cin >> x; set.insert(x); }
    while (q--) { std::cin >> x; std::cout << set.count(x) << '\n'; }
}
