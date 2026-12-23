#include <iostream>
#include <random>
#include <string>

int main(int, char** argv) {
    std::mt19937 rng((unsigned)std::stoul(argv[1]));
    int n = 10 + rng() % 25;
    int m = n + rng() % (3 * n);
    int top = 1 + rng() % 20;
    std::cout << n << ' ' << m << '\n';
    for (int i = 0; i < m; ++i) {
        int a = rng() % n, b = (a + 1 + rng() % (n - 1)) % n;
        std::cout << a << ' ' << b << ' ' << 1 + rng() % top << '\n';
    }
}
