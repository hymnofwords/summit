#pragma once
#include <bits/stdc++.h>

// Rooms 1..n in a row. A hidden guest moves to a neighbouring room every night.
// [region schedule]
inline std::vector<int> nightlyChecks(int n) {
    std::vector<int> rooms;
    if (n == 1) rooms = {1};
    else if (n == 2) rooms = {1, 1};
    else {
        for (int r = 2; r <= n - 1; ++r) rooms.push_back(r);
        for (int r = n - 1; r >= 2; --r) rooms.push_back(r);
    }
    return rooms;
}
// [endregion]

// One night: the guest is not in `checked`, then moves. Bit r-1 means "could be in room r".
inline unsigned long long after(unsigned long long rooms, int checked, int n) {
    rooms &= ~(1ULL << (checked - 1));
    const unsigned long long all = n == 64 ? ~0ULL : (1ULL << n) - 1;
    return ((rooms << 1) | (rooms >> 1)) & all;
}
