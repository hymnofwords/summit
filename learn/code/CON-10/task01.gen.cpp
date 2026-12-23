#include <algorithm>
#include <iostream>
#include <numeric>
#include <random>
#include <string>
#include <vector>

int main(int, char** argv) {
    std::mt19937 rng(static_cast<unsigned>(std::stoul(argv[1])));
    std::vector<int> days(40);
    std::iota(days.begin(), days.end(), 1);
    std::shuffle(days.begin(), days.end(), rng);
    const int contests = static_cast<int>(rng() % 25), rows = 1 + static_cast<int>(rng() % 8);
    std::cout << contests << ' ' << rows << '\n';
    for (int i = 0; i < contests; ++i) std::cout << days[i] << ' ';
    std::cout << '\n';
    for (int i = 0; i < rows; ++i) std::cout << 1 + rng() % 30 << ' ' << "AHES"[rng() % 4] << '\n';
}
