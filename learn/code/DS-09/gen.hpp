#pragma once
#include <iostream>
#include <random>
#include <string>
// Prints one random case; `types` is the number of operation types used by the suite.
inline int generate(char** argv, int types) {
    std::mt19937 rng(static_cast<unsigned>(std::stoul(argv[1])));
    auto pick = [&](int lo, int hi) { return lo + static_cast<int>(rng() % static_cast<unsigned>(hi - lo + 1)); };
    int n = pick(1, 12), q = pick(1, 30);
    std::cout << n << ' ' << q << '\n';
    for (int i = 0; i < n; ++i) std::cout << pick(-6, 6) << ' ';
    std::cout << '\n';
    for (int i = 0; i < q; ++i) {
        int l = pick(0, n - 1), r = pick(0, n - 1);
        if (l > r) std::swap(l, r);
        std::cout << (i == q - 1 ? types : pick(1, types)) << ' ' << l << ' ' << r << ' '
                  << pick(-6, 6) << ' ' << pick(-4, 4) << '\n';
    }
    return 0;
}
