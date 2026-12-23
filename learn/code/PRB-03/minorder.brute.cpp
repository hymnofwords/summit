#include <bit>
#include <iostream>
#include <numeric>
int main() {
    int u;
    unsigned a, b;
    std::cin >> u >> a >> b;
    int both = std::popcount(a & b), either = std::popcount(a | b);
    int g = std::gcd(both, either);
    std::cout << both / g << '/' << either / g << '\n';
}
