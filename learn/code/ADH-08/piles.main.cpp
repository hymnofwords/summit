#include <iostream>
#include "piles.hpp"
int main() {
    int n;
    std::cin >> n;
    std::vector<long long> p(n);
    for (auto& x : p) std::cin >> x;
    long long want = fewest_carries(p);
    auto moves = carry_plan(p);
    auto now = p;
    bool good = static_cast<long long>(moves.size()) == want;
    for (auto [a, b] : moves) {
        good &= std::abs(a - b) == 1 && now[a] > 0;
        --now[a];
        ++now[b];
    }
    for (auto x : now) good &= x == now[0];
    if (good) std::cout << want << '\n';
    else std::cout << "BROKEN\n";
}
