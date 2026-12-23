#include <iostream>
#include <string>
#include "path.hpp"
int main() {
    int n;
    std::cin >> n;
    std::vector<std::string> win(n);
    for (auto& row : win) std::cin >> row;
    long long asked = 0;
    auto line = lineUp(n, [&](int a, int b) { ++asked; return win[a][b] == '1'; });
    for (int i = 0; i < n; ++i) std::cout << (i ? " " : "") << line[i] + 1;
    std::cout << '\n' << asked << '\n';
}
