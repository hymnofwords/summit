#include <algorithm>
#include <iostream>
#include <numeric>
#include <random>
#include <utility>
#include <vector>

// Odd rings joined by a few random edges: up to 120 vertices.
int main(int, char** argv) {
    std::mt19937 rng((unsigned)std::stoul(argv[1]));
    int n = 20 + rng() % 101;
    std::vector<int> label(n);
    std::iota(label.begin(), label.end(), 0);
    std::shuffle(label.begin(), label.end(), rng);
    std::vector<std::pair<int, int>> e;
    for (int start = 0; start < n;) {
        int len = std::min<int>(n - start, 1 + 2 * (rng() % 5));
        for (int i = 0; i + 1 < len; ++i) e.push_back({label[start + i], label[start + i + 1]});
        if (len > 2) e.push_back({label[start], label[start + len - 1]});
        start += len;
    }
    for (int i = rng() % n; i > 0; --i) {
        int a = rng() % n, b = rng() % n;
        if (a != b) e.push_back({a, b});
    }
    std::shuffle(e.begin(), e.end(), rng);
    std::cout << n << ' ' << e.size() << '\n';
    for (auto [a, b] : e) std::cout << a << ' ' << b << '\n';
}
