#include <iostream>
#include "trade.hpp"
int main() {
    std::vector<long long> a{3, 8, 1, 6, 2}, b{5, 2, 9, 1, 3};
    long long m = 10;
    int k = 1;
    std::cout << "| Move | Adds | Cells 0..4 afterwards |\n|---|---|---|\n";
    auto s = a;
    auto show = [&](const char* name, long long d) {
        std::cout << "| " << name << " | " << d << " | `";
        for (std::size_t i = 0; i < s.size(); ++i) std::cout << (i ? " " : "") << s[i];
        std::cout << "` |\n";
    };
    show("start", 0);
    for (auto mv : trade_moves(a, b, k, m)) {
        s[mv.at] = (s[mv.at] + mv.amount) % m;
        s[mv.at + k] = (s[mv.at + k] + mv.amount) % m;
        std::string name = "cells " + std::to_string(mv.at) + " and " + std::to_string(mv.at + k);
        show(name.c_str(), mv.amount);
    }
    std::cout << "\nTarget `5 2 9 1 3`. The test says " << (can_trade(a, b, k, m) ? "YES" : "NO") << ".\n";
}
