#pragma once
#include <vector>

// [region bell]
// b[n] = ways to split n labelled items into groups. Exact up to n = 25.
inline std::vector<long long> bell_numbers(int n) {
    std::vector<long long> b{1}, row{1};
    for (int i = 1; i <= n; ++i) {
        std::vector<long long> next{row.back()};            // start with the previous row's end
        for (long long above : row) next.push_back(next.back() + above);
        row = next;
        b.push_back(row.front());
    }
    return b;
}
// [endregion]

// [region unrank]
// The index-th (0-based) grouping of n items, written as one group label per item.
// Labels appear in order: the first item gets 0, a new group gets the next unused number.
inline std::vector<int> grouping(int n, long long index) {
    std::vector<std::vector<long long>> finish(n + 1, std::vector<long long>(n + 2, 1));
    for (int left = 1; left <= n; ++left)
        for (int used = 0; used + left <= n; ++used)       // join an old group, or open one
            finish[left][used] = used * finish[left - 1][used] + finish[left - 1][used + 1];
    std::vector<int> label;
    int used = 0;
    for (int left = n - 1; left >= 0; --left) {
        long long each = finish[left][used];                // completions after joining an old group
        int g = 0;
        while (g < used && index >= each) {
            index -= each;
            ++g;
        }
        label.push_back(g);
        if (g == used) ++used;
    }
    return label;
}
// [endregion]
