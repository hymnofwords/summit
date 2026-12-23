#include <iostream>
#include <vector>
int main() {
    int n;
    long long k;
    std::cin >> n >> k;
    std::vector<int> p(n), q(n);
    for (int i = 0; i < n; ++i) { std::cin >> p[i]; --p[i]; q[i] = i; }
    // Every circle length up to 8 divides 840, so whole blocks of 840 presses change nothing.
    for (long long t = 0; t < k % 840; ++t)
        for (int i = 0; i < n; ++i) q[i] = p[q[i]];
    for (int x : q) std::cout << x + 1 << ' ';
    std::cout << '\n';
}
