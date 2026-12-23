#include <iostream>
#include <random>
#include <string>
int main(int, char** argv) {
    std::mt19937 rng(std::stoul(argv[1]));
    int n = 1 + rng() % 25, q = 30;
    auto val = [&] { return static_cast<int>(rng() % 21) - 10; };
    std::cout << n << ' ' << q << '\n';
    for (int i = 0; i < n; ++i) std::cout << val() << ' ';
    std::cout << '\n';
    while (q--) {
        int type = 1 + rng() % 4, l = rng() % n, r = rng() % n;
        if (l > r) std::swap(l, r);
        int x = type == 3 ? 1 + static_cast<int>(rng() % (r - l + 1)) : val();
        std::cout << type << ' ' << l << ' ' << r << ' ' << x << '\n';
    }
}
