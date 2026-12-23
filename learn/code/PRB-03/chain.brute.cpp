#include <cstdint>
#include <iostream>
#include <set>
int main() {
    int slots, q;
    std::cin >> slots >> q;
    std::set<std::uint32_t> set;
    while (q--) {
        char op;
        std::uint32_t x;
        std::cin >> op >> x;
        if (op == '+') set.insert(x);
        else if (op == '-') set.erase(x);
        else std::cout << set.count(x) << '\n';
    }
}
