#include <iostream>
#include "sos.hpp"
// Input: n, then 2^n values. Output: the subset sum of every mask.
int main() {
    int n;
    std::cin >> n;
    std::vector<long long> f(std::size_t{1} << n);
    for (auto& x : f) std::cin >> x;
    auto slow = subset_sums_slow(f);
    subset_sums(f);
    if (slow != f) std::cout << "MISMATCH\n";
    for (auto x : f) std::cout << x << ' ';
    std::cout << '\n';
}
