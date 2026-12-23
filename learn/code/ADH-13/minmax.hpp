#pragma once
#include <bits/stdc++.h>

// Smallest and largest of n distinct hidden values. less(i, j) asks "is value i smaller than value j?".
// [region minmax]
template <class Less>
std::pair<int, int> minAndMax(int n, Less less) {
    int low = 0, high = 0, next = 1;
    if (n % 2 == 0) {                                        // even: the first pair costs one question
        if (less(0, 1)) high = 1; else low = 1;
        next = 2;
    }
    for (; next + 1 < n; next += 2) {                        // three questions for each further pair
        const bool firstSmaller = less(next, next + 1);
        const int small = firstSmaller ? next : next + 1, large = firstSmaller ? next + 1 : next;
        if (less(small, low)) low = small;
        if (less(high, large)) high = large;
    }
    return {low, high};
}
// [endregion]
