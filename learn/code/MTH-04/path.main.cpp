#include <iostream>
#include <set>
#include "path.hpp"
int main() {
    int n;
    std::cin >> n;
    std::vector<std::string> b(n);
    for (auto& r : b) std::cin >> r;
    auto line = winning_line(b);
    bool ok = static_cast<int>(std::set<int>(line.begin(), line.end()).size()) == n;
    for (std::size_t i = 0; i + 1 < line.size(); ++i) ok = ok && b[line[i]][line[i + 1]] == '1';
    std::cout << (ok ? "OK" : "BAD") << '\n';
}
