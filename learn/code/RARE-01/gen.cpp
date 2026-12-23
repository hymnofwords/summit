#include <algorithm>
#include <iostream>
#include <numeric>
#include <random>
#include <utility>
#include <vector>

int main(int, char** argv) {
    std::mt19937 rng((unsigned)std::stoul(argv[1]));
    int n = 1 + rng() % 14;
    int percent = 8 + rng() % 50;
    std::vector<int> label(n);
    std::iota(label.begin(), label.end(), 0);
    std::shuffle(label.begin(), label.end(), rng);
    std::vector<std::pair<int, int>> e;
    for (int a = 0; a < n; ++a)
        for (int b = a + 1; b < n; ++b)
            if ((int)(rng() % 100) < percent) e.push_back({label[a], label[b]});
    std::shuffle(e.begin(), e.end(), rng);
    if (!e.empty() && rng() % 5 == 0) e.push_back(e.front());
    std::cout << n << ' ' << e.size() << '\n';
    for (auto [a, b] : e) std::cout << a << ' ' << b << '\n';
}
