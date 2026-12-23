#include <cstdlib>
#include <iostream>
#include <random>
#include <string>
#include <vector>
int main(int, char** argv) {
    std::mt19937 rng(std::atoi(argv[1]));
    int n = 1 + rng() % 9;
    std::vector<std::string> win(n, std::string(n, '0'));
    for (int a = 0; a < n; ++a)
        for (int b = a + 1; b < n; ++b)
            if (rng() % 2) win[a][b] = '1';
            else win[b][a] = '1';
    std::cout << n << '\n';
    for (auto& row : win) std::cout << row << '\n';
}
