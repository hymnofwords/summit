#define SUMMIT_TEST
#include "Sum.cpp"
#include <cassert>
#include <random>
#include <sstream>

int main() {
    assert(sum_values({3, -2, 9}) == 10);
    assert(sum_values({}) == 0);
    assert(sum_values({2000000000LL, 2000000000LL}) == 4000000000LL);
    assert(sum_values({-1000000000LL, -2000000000LL}) == -3000000000LL);

    std::istringstream eof_case("3 -2 9 100");
    assert(sum_until_eof(eof_case) == 110);

    std::mt19937_64 gen(10101);
    for (int t = 0; t < 5000; ++t) {
        int n = static_cast<int>(gen() % 50);
        std::vector<i64> arr(n);
        __int128 oracle = 0;
        for (int i = 0; i < n; ++i) {
            arr[i] = static_cast<i64>(gen() % 2000000001ULL) - 1000000000LL;
            oracle += arr[i];
        }
        assert(static_cast<__int128>(sum_values(arr)) == oracle);
    }

    std::cout << "PASS A01: 5 boundary checks and 5000 differential tests\n";
    return 0;
}
