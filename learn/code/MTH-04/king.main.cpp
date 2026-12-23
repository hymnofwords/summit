#include <iostream>
#include <string>
#include "teams.hpp"
int main() {
    int n;
    std::cin >> n;
    std::vector<std::vector<bool>> b(n, std::vector<bool>(n, false));
    for (int u = 0; u < n; ++u) {
        std::string row;
        std::cin >> row;
        for (int v = 0; v < n; ++v) b[u][v] = row[v] == '1';
    }
    std::cout << champion(b) + 1 << '\n';
}
