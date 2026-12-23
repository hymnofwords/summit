#include <iostream>
#include "bloom.hpp"
int main() {
    int bits, k, n;
    std::cin >> bits >> k >> n;
    std::vector<std::uint64_t> keys(n);
    for (auto& x : keys) std::cin >> x;
    BloomFilter filter(bits, k, 12345);
    for (auto x : keys) filter.insert(x);
    for (auto x : keys) std::cout << (filter.maybe_contains(x) ? "maybe" : "no") << '\n';
}
