#pragma once
#include <algorithm>
#include <array>
#include <string>

// Use exactly left[0] a's, left[1] b's and left[2] c's so that no two neighbours are equal.
// Return the word that comes first in dictionary order, or "" if there is none.
// [region fits]
// Can the remaining letters be written after the letter `last` (3 = nothing yet)?
bool fits(const std::array<int, 3>& left, int last) {
    int total = left[0] + left[1] + left[2];
    for (int k = 0; k < 3; ++k) {
        int room = k == last ? total / 2 : (total + 1) / 2;
        if (left[k] > room) return false;
    }
    return true;
}
// [endregion]

// [region solve]
std::string first_word(std::array<int, 3> left) {
    std::string word;
    int last = 3;
    if (!fits(left, last)) return "";
    int total = left[0] + left[1] + left[2];
    for (int i = 0; i < total; ++i)
        for (int k = 0; k < 3; ++k) {          // try a, then b, then c
            if (k == last || left[k] == 0) continue;
            --left[k];
            if (fits(left, k)) {               // the rest can still be finished
                word += static_cast<char>('a' + k);
                last = k;
                break;
            }
            ++left[k];                         // no: put it back and try the next
        }
    return word;
}
// [endregion]
