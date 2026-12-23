#pragma once
#include "root.hpp"

// The arrangement reached by pressing the shuffle button k times.
// [region solve]
std::vector<int> power(const std::vector<int>& p, long long k) {
    std::vector<int> result(p.size());
    for (const auto& ring : circles(p)) {
        long long len = static_cast<long long>(ring.size());
        long long turn = k % len;                  // whole turns change nothing
        for (long long t = 0; t < len; ++t)
            result[ring[t]] = ring[(t + turn) % len];
    }
    return result;
}
// [endregion]
