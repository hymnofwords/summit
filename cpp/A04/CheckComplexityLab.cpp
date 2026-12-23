#define SUMMIT_TEST
#include "ComplexityLab.cpp"
#include <cassert>
#include <random>

int main() {
    // Verify exact triangular count n*(n-1)/2
    for (int n : {0, 1, 2, 10, 100}) {
        std::vector<i64> a(n);
        for (int i = 0; i < n; ++i) a[i] = i;
        auto q = all_pairs_duplicate(a);
        assert(!q.has_duplicate);
        assert(q.operations == static_cast<i64>(n) * (n - 1) / 2);
        auto s = sorted_duplicate(a);
        assert(!s.has_duplicate);
    }

    std::mt19937 gen(40404);
    for (int t = 0; t < 5000; ++t) {
        int n = static_cast<int>(gen() % 40);
        std::vector<i64> a(n);
        for (int i = 0; i < n; ++i) a[i] = static_cast<i64>(gen() % 60);
        auto q = all_pairs_duplicate(a);
        auto s = sorted_duplicate(a);
        assert(q.has_duplicate == s.has_duplicate);
        assert(q.operations == static_cast<i64>(n) * (n - 1) / 2);
    }

    std::cout << "PASS A04: triangular operation identity and 5000 differential tests\n";
    return 0;
}
