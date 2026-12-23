#include <iostream>
#include <random>
#include <string>
int main(int, char** argv) {
    std::mt19937 rng(std::stoul(argv[1]));
    int n = 1 + rng() % 20, q = 35;
    auto val = [&] { return static_cast<int>(rng() % 9) - 4; };
    std::cout << n << ' ' << q << '\n';
    for (int i = 0; i < n; ++i) std::cout << val() << ' ';
    std::cout << '\n';
    while (q--) {
        int type = 1 + rng() % 3;
        if (type == 1) { std::cout << 1 << ' ' << rng() % n << ' ' << val() << '\n'; continue; }
        int l = rng() % n, r = rng() % n;
        if (l > r) std::swap(l, r);
        std::cout << type << ' ' << l << ' ' << r << ' ' << val() << '\n';
    }
}
