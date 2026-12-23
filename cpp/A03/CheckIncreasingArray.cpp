#define SUMMIT_TEST
#include "IncreasingArray.cpp"
#include <algorithm>
#include <cassert>
#include <random>

static i64 oracle_nondecreasing(const std::vector<i64>& a) {
    i64 ans = 0;
    for (std::size_t i = 0; i < a.size(); ++i) {
        i64 pref_max = *std::max_element(a.begin(), a.begin() + static_cast<std::ptrdiff_t>(i + 1));
        ans += pref_max - a[i];
    }
    return ans;
}

int main() {
    assert(min_nondecreasing_cost({8, 3, 7, 10}) == 6);
    assert(min_nondecreasing_cost({5}) == 0);
    assert(min_nondecreasing_cost({}) == 0);
    assert(min_nondecreasing_cost({1000000000LL, 1, 1, 1}) == 2999999997LL);
    assert(min_strictly_increasing_cost({5, 5, 5}) == 3);
    assert(min_strictly_increasing_cost({8, 3, 7, 10}) == 10); // -> 8, 9 (+6), 10 (+3), 11 (+1) = 10

    std::mt19937 gen(30303);
    for (int t = 0; t < 5000; ++t) {
        int n = static_cast<int>(gen() % 30);
        std::vector<i64> a(n);
        for (int i = 0; i < n; ++i) a[i] = static_cast<i64>(gen() % 100) - 50;
        assert(min_nondecreasing_cost(a) == oracle_nondecreasing(a));
    }

    std::cout << "PASS A03: boundary checks and 5000 differential tests\n";
    return 0;
}
