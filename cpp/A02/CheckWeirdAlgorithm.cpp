#define SUMMIT_TEST
#include "WeirdAlgorithm.cpp"
#include <algorithm>
#include <cassert>

int main() {
    assert((weird_trace(1) == std::vector<i64>{1}));
    assert((weird_trace(2) == std::vector<i64>{2, 1}));
    assert((weird_trace(3) == std::vector<i64>{3, 10, 5, 16, 8, 4, 2, 1}));

    // n = 113383 peaks at 2,482,111,348 which overflows signed 32-bit int.
    auto large = weird_trace(113383);
    assert(!large.empty() && large.front() == 113383 && large.back() == 1);
    assert(*std::max_element(large.begin(), large.end()) > 2147483647LL);

    // Step-limit variation
    assert((weird_trace_limited(3, 2) == std::vector<i64>{3, 10, 5}));
    assert((weird_trace_limited(1, 5) == std::vector<i64>{1}));

    // Invariant check on all n in 1..2000
    for (i64 start = 1; start <= 2000; ++start) {
        auto seq = weird_trace(start);
        assert(!seq.empty() && seq.front() == start && seq.back() == 1);
        for (std::size_t i = 0; i + 1 < seq.size(); ++i) {
            assert(seq[i] != 1);
            i64 expected = (seq[i] % 2 == 0) ? (seq[i] / 2) : (3 * seq[i] + 1);
            assert(seq[i + 1] == expected);
        }
    }

    std::cout << "PASS A02: 6 boundary checks and 2000 trajectory invariant checks\n";
    return 0;
}
