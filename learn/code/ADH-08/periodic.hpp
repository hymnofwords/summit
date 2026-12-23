#pragma once
#include <algorithm>
#include <map>
#include <vector>

// Change as few entries as possible so that every block of k neighbours has the same sum.
// [region solve]
// Two neighbouring blocks share k-1 entries, so equal sums means a[i] == a[i+k].
// Each remainder class is therefore one value, chosen on its own.
long long fewest_changes(const std::vector<long long>& a, std::size_t k) {
    long long changes = 0;
    for (std::size_t start = 0; start < k && start < a.size(); ++start) {
        std::map<long long, long long> count;
        long long size = 0, best = 0;
        for (std::size_t i = start; i < a.size(); i += k) {
            best = std::max(best, ++count[a[i]]);
            ++size;
        }
        changes += size - best;      // keep the commonest value, rewrite the rest
    }
    return changes;
}
// [endregion]
