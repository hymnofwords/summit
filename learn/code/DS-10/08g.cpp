#include <iostream>
#include <random>
#include <string>
int main(int, char** argv) {
    std::mt19937 rng(std::stoul(argv[1]));
    int n = 1 + rng() % 9, m = 1 + rng() % 9, q = 30;
    auto val = [&] { return static_cast<int>(rng() % 101) - 50; };
    std::cout << n << ' ' << m << ' ' << q << '\n';
    for (int i = 0; i < n * m; ++i) std::cout << val() << ' ';
    std::cout << '\n';
    while (q--) {
        if (rng() % 3 == 0) { std::cout << 1 << ' ' << rng() % n << ' ' << rng() % m << ' ' << val() << '\n'; continue; }
        int a = rng() % n, b = rng() % n, c = rng() % m, d = rng() % m;
        if (a > b) std::swap(a, b);
        if (c > d) std::swap(c, d);
        std::cout << 2 << ' ' << a << ' ' << b << ' ' << c << ' ' << d << '\n';
    }
}
