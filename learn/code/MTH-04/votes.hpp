#pragma once
#include <vector>

// [region vote]
// The value held by more than half of the stream, or -1 when there is none. Values are >= 0.
inline int majority(const std::vector<int>& stream) {
    int candidate = -1, unpaired = 0;
    for (int z : stream) {
        if (unpaired == 0) candidate = z, unpaired = 1;
        else unpaired += z == candidate ? 1 : -1;
    }
    std::size_t seen = 0;  // the second pass: the invariant alone does not promise a majority
    for (int z : stream) seen += z == candidate;
    return 2 * seen > stream.size() ? candidate : -1;
}
// [endregion]
