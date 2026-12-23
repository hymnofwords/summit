#pragma once
#include <map>
#include <vector>

// Sum, over all non-empty subarrays, of the number of different values inside.
// [region solve]
long long sum_distinct(const std::vector<int>& a) {
    long long n = static_cast<long long>(a.size()), total = 0;
    std::map<int, long long> last;  // value -> latest index where it was seen
    for (long long i = 0; i < n; ++i) {
        auto it = last.find(a[i]);
        long long previous = it == last.end() ? -1 : it->second;
        // a[i] counts for the subarrays where it is the FIRST copy of its value
        total += (i - previous) * (n - i);
        last[a[i]] = i;
    }
    return total;
}
// [endregion]
