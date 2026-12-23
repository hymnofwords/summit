// Takes some of the twelve lattice points on the circle of radius 5, in order.
#include <iostream>
#include <random>
#include <string>
#include <vector>

int main(int, char** argv) {
    std::mt19937 rng(unsigned(std::stoul(argv[1])));
    const int p[12][2] = {{5, 0}, {4, 3}, {3, 4}, {0, 5}, {-3, 4}, {-4, 3}, {-5, 0}, {-4, -3}, {-3, -4}, {0, -5}, {3, -4}, {4, -3}};
    unsigned mask = rng() % 4096u;
    if (mask == 0) mask = 1;
    std::vector<int> chosen;
    for (int i = 0; i < 12; ++i)
        if (mask >> i & 1) chosen.push_back(i);
    std::cout << chosen.size() << '\n';
    for (int i : chosen) std::cout << p[i][0] << ' ' << p[i][1] << '\n';
}
