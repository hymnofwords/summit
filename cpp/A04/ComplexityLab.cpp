#include <algorithm>
#include <cstdint>
#include <iostream>
#include <vector>

using i64 = long long;

struct PairResult {
    bool has_duplicate;
    i64 operations;
};

PairResult all_pairs_duplicate(const std::vector<i64>& a) {
    i64 ops = 0;
    bool dup = false;
    const std::size_t n = a.size();
    for (std::size_t i = 0; i < n; ++i) {
        for (std::size_t j = i + 1; j < n; ++j) {
            ++ops;
            if (a[i] == a[j]) dup = true;
        }
    }
    return {dup, ops};
}

PairResult sorted_duplicate(std::vector<i64> a) {
    i64 ops = 0;
    std::sort(a.begin(), a.end(), [&](i64 x, i64 y) {
        ++ops;
        return x < y;
    });
    for (std::size_t i = 1; i < a.size(); ++i) {
        ++ops;
        if (a[i] == a[i - 1]) return {true, ops};
    }
    return {false, ops};
}

#ifndef SUMMIT_TEST
int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n = 0;
    if (!(std::cin >> n)) return 0;
    std::vector<i64> a(n);
    for (int i = 0; i < n; ++i) std::cin >> a[i];
    auto r = sorted_duplicate(a);
    std::cout << (r.has_duplicate ? "DUPLICATE" : "DISTINCT") << ' ' << r.operations << '\n';
    return 0;
}
#endif
