#include <cstdlib>
#include <iostream>
#include <random>
#include <string>

int main(int, char** argv) {
    std::mt19937 rng(static_cast<unsigned>(std::strtoull(argv[1], nullptr, 10)));
    auto pick = [&](int lo, int hi) { return std::uniform_int_distribution<int>(lo, hi)(rng); };
    int letters = pick(1, 3), n = pick(1, 40);
    std::string t, p, block;
    if (pick(0, 1) == 0) {                      // a periodic text with a few flips
        int size = pick(1, 6);
        for (int i = 0; i < size; ++i) block += static_cast<char>('a' + pick(0, letters - 1));
        for (int i = 0; i < n; ++i) t += block[i % size];
        if (pick(0, 2) == 0) t[pick(0, n - 1)] = static_cast<char>('a' + pick(0, letters - 1));
    } else {
        for (int i = 0; i < n; ++i) t += static_cast<char>('a' + pick(0, letters - 1));
    }
    if (pick(0, 1) == 0) {
        int start = pick(0, n - 1);
        p = t.substr(start, pick(1, std::min(8, n - start)));
    } else {
        for (int i = pick(1, 5); i > 0; --i) p += static_cast<char>('a' + pick(0, letters - 1));
    }
    std::cout << t << ' ' << p << '\n' << 12 << '\n';
    for (int k = 0; k < 12; ++k) {
        int a = pick(0, n - 1), b = pick(0, n - 1);
        std::cout << a << ' ' << pick(0, n - a) << ' ' << b << ' ' << pick(0, n - b) << '\n';
    }
}
