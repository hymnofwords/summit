#include <chrono>
#include <iostream>
#include "universal.hpp"
int main() {
    int slots, q;
    std::cin >> slots >> q;
    std::mt19937_64 rng(std::chrono::steady_clock::now().time_since_epoch().count());
    ChainedSet set(slots, rng);
    while (q--) {
        char op;
        std::uint32_t x;
        std::cin >> op >> x;
        if (op == '+') set.insert(x);
        else if (op == '-') set.erase(x);
        else std::cout << (set.contains(x) ? 1 : 0) << '\n';
    }
}
