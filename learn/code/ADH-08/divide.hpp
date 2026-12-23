#pragma once
#include <vector>

// n different positive whole numbers, each of which divides their total.
// [region solve]
// Valid for n = 1 and for 3 <= n <= 60; there is no such list for n = 2.
std::vector<long long> all_divide_the_sum(int n) {
    if (n == 1) return {1};
    if (n == 2) return {};
    std::vector<long long> a{1, 2, 3};
    long long sum = 6;
    while (static_cast<int>(a.size()) < n) {
        a.push_back(sum);   // the new number is the old total
        sum *= 2;           // so the total doubles
    }
    return a;
}
// [endregion]
