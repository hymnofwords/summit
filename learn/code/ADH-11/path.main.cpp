#include <iostream>
#include <string>
#include "path.hpp"
// Input: n, then an n x n table of 0/1 where row a, column b is 1 when a beats b. This table is the judge.
int main() {
    int n;
    std::cin >> n;
    std::vector<std::string> win(n);
    for (auto& row : win) std::cin >> row;
    long long asked = 0;
    auto line = lineUp(n, [&](int a, int b) { ++asked; return win[a][b] == '1'; });
    std::vector<bool> seen(n, false);
    for (int v : line) {
        if (seen[v]) return 1;
        seen[v] = true;
    }
    if (static_cast<int>(line.size()) != n || asked > lineUpLimit(n)) return 1;
    for (int i = 0; i + 1 < n; ++i)
        if (win[line[i]][line[i + 1]] != '1') return 1;
    std::cout << "OK\n";
}
