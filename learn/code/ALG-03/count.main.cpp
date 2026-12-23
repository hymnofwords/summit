#include <iostream>
#include "count.hpp"
// Input: n, then n numbers. Output: distinct values (any, non-empty), ways per value, sum.
int main() {
    int n;
    std::cin >> n;
    std::vector<std::uint64_t> a(n);
    for (auto& x : a) std::cin >> x;
    SubsetCounts c = count_subsets(a);
    std::cout << c.distinct_any << ' ' << c.distinct_nonempty << ' ' << c.ways_each << ' ' << c.sum_of_values << '\n';
}
