#include <iostream>
#include <random>
#include <string>
int main(int, char** argv) {
    std::mt19937 rng(std::stoul(argv[1]));
    int n = 1 + rng() % 25, q = 20;
    auto val = [&] { return static_cast<int>(rng() % 11) - 5; };
    std::cout << n << ' ' << q << '\n';
    for (int i = 0; i < n; ++i) std::cout << val() << ' ' << val() << '\n';
    while (q--) {
        int a = val(), b = val(), c = val(), d = val();
        if (a > b) std::swap(a, b);
        if (c > d) std::swap(c, d);
        std::cout << a << ' ' << b << ' ' << c << ' ' << d << '\n';
    }
}
