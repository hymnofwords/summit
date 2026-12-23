#include <cstdint>
#include <iostream>
#include <vector>

using i64 = long long;

i64 sum_values(const std::vector<i64>& values) {
    i64 total = 0;
    for (i64 v : values) {
        total += v;
    }
    return total;
}

i64 sum_until_eof(std::istream& in) {
    i64 total = 0;
    i64 value = 0;
    while (in >> value) {
        total += value;
    }
    return total;
}

#ifndef SUMMIT_TEST
int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n = 0;
    if (!(std::cin >> n)) return 0;
    std::vector<i64> values(n);
    for (int i = 0; i < n; ++i) {
        std::cin >> values[i];
    }
    std::cout << sum_values(values) << '\n';
    return 0;
}
#endif
