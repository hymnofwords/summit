#include <algorithm>
#include <iostream>
#include <utility>
#include <vector>
int main() {
    int n;
    long long x;
    std::cin >> n >> x;
    std::vector<std::pair<long long, long long>> c(n);
    for (auto& [a, b] : c) std::cin >> a >> b;
    std::sort(c.begin(), c.end());
    __int128 best = 0;
    do {
        __int128 s = x;
        for (auto [a, b] : c) s = s * a + b;
        best = std::max(best, s);
    } while (std::next_permutation(c.begin(), c.end()));
    std::cout << static_cast<long long>(best % 1'000'000'007) << '\n';
}
